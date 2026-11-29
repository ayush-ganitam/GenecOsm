/*
 * Genec⊙sm - Phase 2 Edge Telemetry Firmware
 * ESP32 + MAX30102 -> JSON lines over USB serial @ 115200
 */

#include <Wire.h>
#include "MAX30105.h"
#include "spo2_algorithm.h"

#define SDA_PIN 21
#define SCL_PIN 22
#define BAUD_RATE 115200

#define BUF_LEN 100
#define STEP 25
#define FINGER_IR_THRESHOLD 50000UL
#define SENSOR_TIMEOUT_MS 2000UL
#define SMOOTH_N 4

MAX30105 particleSensor;

uint32_t irBuffer[BUF_LEN];
uint32_t redBuffer[BUF_LEN];

int32_t spo2;
int8_t validSPO2;
int32_t heartRate;
int8_t validHeartRate;

int32_t hrHist[SMOOTH_N];
int32_t spHist[SMOOTH_N];
uint8_t histCount = 0;
uint8_t histIdx = 0;

unsigned long lastStatusMs = 0;

bool initSensor()
{
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(400000);
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) return false;

  byte ledBrightness = 60;
  byte sampleAverage = 4;
  byte ledMode = 2;
  int sampleRate = 100;
  int pulseWidth = 411;
  int adcRange = 4096;
  particleSensor.setup(ledBrightness, sampleAverage, ledMode, sampleRate, pulseWidth, adcRange);
  return true;
}

bool readSamples(uint8_t from)
{
  for (uint8_t i = from; i < BUF_LEN; i++)
  {
    unsigned long t0 = millis();
    while (!particleSensor.available())
    {
      particleSensor.check();
      if (millis() - t0 > SENSOR_TIMEOUT_MS) return false;
      yield();
    }
    redBuffer[i] = particleSensor.getRed();
    irBuffer[i] = particleSensor.getIR();
    particleSensor.nextSample();
  }
  return true;
}

void sendError(const char *msg)
{
  Serial.print("{\"error\": \"");
  Serial.print(msg);
  Serial.println("\"}");
}

void sendStatus(const char *status)
{
  if (millis() - lastStatusMs < 1000) return;
  lastStatusMs = millis();
  Serial.print("{\"type\": \"status\", \"status\": \"");
  Serial.print(status);
  Serial.print("\", \"ts\": ");
  Serial.print(millis());
  Serial.println("}");
}

const char *edgeAlert(int32_t hr, int32_t sp)
{
  if (sp < 92) return "LOW_SPO2";
  if (hr > 120) return "TACHYCARDIA";
  if (hr < 50) return "BRADYCARDIA";
  return "none";
}

void resetHistory() { histCount = 0; histIdx = 0; }

void pushAndSend(int32_t hr, int32_t sp)
{
  hrHist[histIdx] = hr;
  spHist[histIdx] = sp;
  histIdx = (histIdx + 1) % SMOOTH_N;
  if (histCount < SMOOTH_N) histCount++;

  int32_t hrSum = 0, spSum = 0;
  for (uint8_t i = 0; i < histCount; i++) { hrSum += hrHist[i]; spSum += spHist[i]; }
  int32_t hrAvg = hrSum / histCount;
  int32_t spAvg = spSum / histCount;

  Serial.print("{\"type\": \"vitals\", \"heart_rate\": ");
  Serial.print(hrAvg);
  Serial.print(", \"spo2\": ");
  Serial.print(spAvg);
  Serial.print(", \"finger\": true, \"alert\": \"");
  Serial.print(edgeAlert(hrAvg, spAvg));
  Serial.print("\", \"ts\": ");
  Serial.print(millis());
  Serial.println("}");
}

bool fingerPresent()
{
  uint32_t sum = 0;
  for (uint8_t i = BUF_LEN - 10; i < BUF_LEN; i++) sum += irBuffer[i];
  return (sum / 10) > FINGER_IR_THRESHOLD;
}

void setup()
{
  Serial.begin(BAUD_RATE);
  delay(500);
}

void loop()
{
  while (!initSensor())
  {
    sendError("MAX30102 was not found. Please check wiring/power.");
    delay(1000);
  }
  resetHistory();

  while (!readSamples(0))
  {
    sendError("MAX30102 stopped responding during warm-up.");
    delay(500);
  }
  sendStatus("warming_up");

  while (true)
  {
    memmove(redBuffer, redBuffer + STEP, (BUF_LEN - STEP) * sizeof(uint32_t));
    memmove(irBuffer, irBuffer + STEP, (BUF_LEN - STEP) * sizeof(uint32_t));

    if (!readSamples(BUF_LEN - STEP))
    {
      sendError("MAX30102 stopped responding. Reinitialising.");
      break;
    }

    if (!fingerPresent())
    {
      resetHistory();
      sendStatus("no_finger");
      continue;
    }

    maxim_heart_rate_and_oxygen_saturation(irBuffer, BUF_LEN, redBuffer,
                                           &spo2, &validSPO2, &heartRate, &validHeartRate);

    if (validSPO2 == 1 && validHeartRate == 1 &&
        heartRate > 30 && heartRate < 200 && spo2 > 50 && spo2 <= 100)
    {
      pushAndSend(heartRate, spo2);
    }
    else
    {
      sendStatus("warming_up");
    }
  }
}
