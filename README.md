# Genec⊙sm

**Quantum-Classical Care Continuity, Follow-Up Triage & Precision Genomic Protocol Engine**

**Built for BIOFORGE 2026**  
**Team Name:** Epoch Drifters  
**Track 2:** Patient Follow-Up and Care Continuity  
*Interdisciplinary Healthcare Innovation Hackathon | Dayananda Sagar College of Engineering (DSCE), Bengaluru (with Mentorship from AssistHealth)*

> **Intellectual Property & Patent Notice:** The core algorithmic innovations and architectural paradigms governing this system—specifically the zero-dependency deterministic clinical Domain-Specific Language (DSL) compiler and the quantum-inspired Quadratic Unconstrained Binary Optimization (QUBO) combinatorial selection and triage matrix—are protected under an officially filed patent specification.

---

## 1. What Genec⊙sm Does & How It Transforms Patient Care

**Genec⊙sm** is an end-to-end computational care-continuity and precision clinical matching platform engineered to prevent patient drop-offs, close overdue diagnostic loops, and accelerate life-saving treatment access. By combining a custom-built **zero-dependency Domain-Specific Language (DSL) compiler** with a **quantum-classical Quadratic Unconstrained Binary Optimization (QUBO) engine**, Genec⊙sm continuously monitors outpatient follow-ups, evaluates patient emergencies, routes patients to nearby care and pharmacy support, and matches structured genomic reports against targeted pharmaceutical protocols—running **100% on standard classical computers**.

### Real-World Clinical Impact: From Stage III Diagnosis to Immediate Precision Care

To understand how **Genec⊙sm** works in practice, consider a patient diagnosed with **Stage III Breast Cancer** navigating a complex, time-critical treatment pathway:

1. **Immediate Emergency & Follow-Up Risk Evaluation:**  
   The moment her clinical record is ingested, Genec⊙sm audits her appointment history, pending pathology/imaging orders, and post-consultation return windows. Her high-severity clinical status and time-sensitive therapeutic window are immediately scored so she is never lost in a passive administrative queue.
2. **Care Continuity & Nearby Pharmacy Connection:**  
   While managing ongoing outpatient care, missed medication refills or delayed local support can rapidly cause clinical deterioration. Genec⊙sm tracks her adherence milestones, schedules priority recovery visits if an appointment is missed, and connects her to nearby pharmacies and care facilities so prescribed supportive therapies remain uninterrupted.
3. **Structured Genomic Report Upload & Biomarker Parsing:**  
   The patient (or her oncology care coordinator) uploads her structured genomic sequencing report—capturing somatic mutations, hormone/HER2 receptor markers, and multi-omic profiles aligned with `TCGA-BRCA` clinical schemas.
4. **QUBO-Driven Comparison Against Pharmaceutical Trial Protocols:**  
   Pharmaceutical sponsors and clinical research organizations publish strict inclusion/exclusion matrices and sample eligibility criteria for targeted therapies. Genec⊙sm compiles these complex regulatory and biomarker rules into formal mathematical constraints via its **DSL Compiler** (`dsl_compiler.py`) and evaluates her genomic profile against active multi-variable protocols using **Quadratic Unconstrained Binary Optimization (QUBO)** (`cohort_optimizer.py`).
5. **Collapsing an 18–20 Month Bottleneck into Real-Time Matching:**  
   Conventionally, pharmaceutical sponsors and clinical teams spend **18 to 20 months** manually sifting through fragmented hospital records, reviewing static reports, and traveling across clinical sites to locate eligible late-stage patients—a delay that costs critical therapeutic time. Genec⊙sm eliminates that 18–20 month search bottleneck: the instant her genomic and clinical profile qualifies, the system flags the match, notifies the sponsoring clinical protocol, and locks her follow-up schedule so her care loop closes rapidly and without error.

---

## 2. Core Healthcare Challenges Solved & Track 2 Mandate Alignment

### Operational Bottlenecks Overcome by Genec⊙sm
* **Preventing Silent Patient Drop-Offs:** Reconciles scheduled appointments against actual attendance logs in real time, flagging no-shows or canceled visits immediately and computing conflict-free recovery schedules.
* **Closing Stalled Diagnostic & Investigation Loops:** Tracks ordered lab panels, imaging studies, and genomic assays across granular lifecycle states (`ORDERED` $\rightarrow$ `SAMPLE_COLLECTED` $\rightarrow$ `PENDING_REVIEW` $\rightarrow$ `CLOSED`), preventing unreviewed reports from delaying clinical decisions.
* **Eliminating 18–20 Month Trial Recruitment & Screening Delays:** Automates multi-variable genomic and clinical eligibility matching via QUBO energy minimization, connecting qualified high-risk patients to targeted pharmaceutical protocols in milliseconds rather than months.
* **Enforcing Deterministic Regulatory & Clinical SLAs:** Translates unstructured clinical follow-up guidelines and FDA compliance rules (ICH E6, 21 CFR) into machine-verified Abstract Syntax Trees (ASTs), ensuring high-risk patients automatically escalate before safety windows expire.

### Track 2 Core Mandate Matrix

| Track 2 Core Mandate | Genec⊙sm Computational Solution | Engine Module |
| :--- | :--- | :--- |
| **Missed Appointment Detection & Recovery** | Tracks scheduled vs. attended encounters, flags no-shows/cancellations in real time, and solves a conflict-free QUBO rescheduling matrix to assign optimal recovery slots. | `cohort_optimizer.py` + FastAPI Scheduler |
| **Pending Investigation Tracking** | Monitors ordered lab panels, genomic/biomarker assays, and imaging workups; flags uncollected specimens or unreviewed reports before clinical decisions stall. | `dsl_compiler.py` + Investigation Ledger |
| **Overdue Follow-Up Identification** | Evaluates elapsed post-consultation return windows against deterministic protocol rules, computing a composite clinical + genomic risk score so high-risk patients surface first. | `dsl_compiler.py` + `cohort_optimizer.py` |
| **Treatment Adherence & Care Loop Closure** | Provides care coordinators and clinicians with unified status views, SLA countdowns, and automated escalation triggers to ensure every diagnostic and therapeutic loop closes. | `extracted_frontend/frontend` |

---

## 3. Complete Architectural Explanation

Genec⊙sm is engineered as a **four-tier decoupled computational architecture** that separates deterministic clinical rule verification from NP-Hard combinatorial optimization:

* **Tier 1 — Clinical, Genomic & Pharmacy-Routing Ingestion Layer:**  
  Ingests patient encounter histories, pending lab/imaging orders, nearby pharmacy availability metadata, and structured genomic reports (`TCGA-BRCA` / JSON schemas). Raw clinical and genomic records are normalized into numerical risk vectors capturing elapsed follow-up days, missed-visit counts, diagnostic turnaround windows, and biomarker severity.

* **Tier 2 — Zero-Dependency Clinical & Regulatory DSL Compiler (`dsl_compiler.py`):**  
  Outpatient follow-up protocols, escalation thresholds, and pharmaceutical trial inclusion/exclusion rules are fed into a custom compiler written in pure Python with zero external parser dependencies. A regex-driven state lexer tokenizes protocol rules into a strongly typed Abstract Syntax Tree (AST) built around `PATIENT`, `FOLLOWUP`, `INVESTIGATION`, `ESCALATE`, `EXCLUDE`, `ARMS`, and `SITES` directives. The semantic analyzer validates temporal dependencies (ensuring lab turnaround SLAs complete prior to follow-up visits) and compiles rules into exact penalty coefficients and eligibility masks in **under 1 millisecond**.

* **Tier 3 — Quantum-Classical QUBO Triage & Cohort Matching Engine (`cohort_optimizer.py`):**  
  Using the eligibility masks and penalty weights emitted by Tier 2, this engine constructs an upper-triangular **QUBO matrix ($Q$)** encoding individual patient urgency and genomic match scores on the diagonal, alongside clinician slot capacities, diagnostic prerequisites, and pharmacy/site constraints on the off-diagonals. The QUBO matrix is mapped onto an **Ising Cost Hamiltonian** and solved via parameterized quantum circuit simulation (**Qiskit Aer**) paired with classical vectorized Ising optimization—running **100% natively on standard classical CPUs** to produce globally optimal triage queues, recovery schedules, and sponsor protocol matches.

* **Tier 4 — Asynchronous REST API & Care-Continuity Dashboard (`FastAPI` + `React`):**  
  The **FastAPI** backend persists appointment records, investigation ledgers, pharmacy connections, and QUBO optimization results in **SQLite**, exposing low-latency REST endpoints to the **React + Tailwind CSS** dashboard. Care coordinators and clinicians view prioritized overdue queues, missed-visit recovery slots, pending diagnostic alerts, and qualified sponsor trial matches to ensure verified care-loop closure. *(A modular edge biometric telemetry bridge in `IoT_Firmware/` is architected as a future Phase-2 implementation.)*

---

## 4. End-to-End System Architecture

```text
+-----------------------------------------------------------------------------------+
|                        GENEC⊙SM END-TO-END SYSTEM ARCHITECTURE                    |
+-----------------------------------------------------------------------------------+
|                                                                                   |
|  [ TIER 1: MULTI-MODAL CLINICAL, GENOMIC & CARE INGESTION ]                       |
|  +-----------------------------------+    +-----------------------------------+   |
|  | Clinical Protocols & Pharma Rules |    | Patient Encounters, Pending Labs, |   |
|  | (Return Windows, Lab SLAs,        |    | Nearby Pharmacy Routing & Genomic |   |
|  |  ICH E6 / 21 CFR Criteria)        |    | Reports (TCGA-BRCA Schema)        |   |
|  +-----------------------------------+    +-----------------------------------+   |
|                    |                                        |                     |
|                    v                                        v                     |
|  [ TIER 2: ZERO-DEPENDENCY COMPILER ]     [ CLINICAL & BIOMARKER VECTORIZER ]     |
|  +-----------------------------------+    +-----------------------------------+   |
|  | Custom Lexer & Recursive-Descent  |    | Emergency Risk, Overdue Decay,    |   |
|  | AST Parser (dsl_compiler.py)      |    | & Mutation Profile Encoder        |   |
|  +-----------------------------------+    +-----------------------------------+   |
|                    |                                        |                     |
|                    v                                        |                     |
|  +-----------------------------------+                      |                     |
|  | Semantic & SLA Compliance Engine  |                      |                     |
|  | (Emits Masks & QUBO Penalties)    |----------+           |                     |
|  +-----------------------------------+          |           |                     |
|                                                 v           v                     |
|  [ TIER 3: QUANTUM-CLASSICAL OPTIMIZATION ENGINE (100% CLASSICAL CPU) ]           |
|  +-----------------------------------------------------------------------------+  |
|  |  QUBO Matrix Formulation:   min E(x) = x^T Q x   (x in {0, 1}^n)            |  |
|  |   -> Diagonal Q_ii: Clinical Urgency + Overdue Decay + Genomic Match Score  |  |
|  |   -> Off-Diagonal Q_ij: Slot Capacity + Lab Turnaround + Exclusion Locks    |  |
|  +-----------------------------------------------------------------------------+  |
|                                                 |                                 |
|                                                 v                                 |
|  +-----------------------------------------------------------------------------+  |
|  |  Ising Hamiltonian Mapping & Qiskit Aer Parameterized Circuit Execution     |  |
|  |   -> Hadamard Superposition (H) + Phase Rotations (R_Z, R_ZZ) + Mixer (R_X) |  |
|  |   -> Graph-Partitioned Classical Statevector / Vectorized Ising Solver      |  |
|  +-----------------------------------------------------------------------------+  |
|                                                 |                                 |
|                                                 v                                 |
|  [ TIER 4: CARE-CONTINUITY APPLICATION & LOOP CLOSURE ]                           |
|  +-----------------------------------+    +-----------------------------------+   |
|  | FastAPI + Uvicorn + SQLite        |--->| React + Tailwind Care Dashboard   |   |
|  | (Triage, Pharmacy & Match Ledger) |    | (Recovery Queues & Sponsor Alerts)|   |
|  +-----------------------------------+    +-----------------------------------+   |
|                                                                                   |
|  ===============================================================================  |
|  [ FUTURE PHASE-2 IMPLEMENTATION ]                                                |
|  ESP32 (HW-463) + MAX30102 PPG Sensor ---> Browser Web Serial API Bridge          |
+-----------------------------------------------------------------------------------+
