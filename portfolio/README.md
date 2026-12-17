# Portfolio

Short, interviewer-friendly engineering case studies will live here. Each one will link to original source code, design files, test evidence, and engineering decisions under `projects/`.

**First evidence-backed milestone:** [FIELDLINK TST-001 wired UART command/response](../projects/FIELDLINK/systems/communications/tests/TST-001_uart/test_report.md) — Arduino Nano firmware, a Python test harness, 100/100 logged PING/PONG responses and documented manual rejection/recovery checks. TST-001 is **closed without rerun**; the original firmware is archived and its unevidenced wired-only partial-input check/build settings are recorded as historical limitations.

**Second verified milestone:** [FIELDLINK TST-002 LoRa bidirectional PING/PONG](../projects/FIELDLINK/systems/communications/tests/TST-002_lora/test_report.md) — 100/100 measured round trips (mean 482.49 ms) through two radios, plus manually observed reset, invalid-command, and partial-command/recovery behavior; original sources archived; RF parameters and range uncharacterized.

**Third verified functional milestone:** [FIELDLINK TST-003 remote status monitoring](../projects/FIELDLINK/systems/communications/tests/TST-003_status/test_report.md) — operator-reported manual demonstration of a two-state C++ Nano state machine, state-dependent PING response, SET acknowledgments, and Python one-shot READY/STANDBY/NO SIGNAL reporting. Exact firmware and host script archived; no TST-003 repeatability statistics or real hardware-health assessment claimed.

**Fourth verified functional milestone:** [FIELDLINK TST-004 continuous status monitoring and link recovery](../projects/FIELDLINK/systems/communications/tests/TST-004_monitoring/test_report.md) — extended one-shot LoRa status queries into continuous Python monitoring, demonstrating READY/STANDBY recognition, NO SIGNAL on deliberate remote power-off, automatic recovery without restarting the host, change-only console output, and distinct startup-event reporting. **CLOSED — manual functional objectives PASS.** Both exact host scripts and an operator-confirmed reconstruction of the remote firmware are archived. Results are transcribed from manually reviewed screenshots; no raw event log, repeatability statistics, or RF traffic reduction is claimed. Actual airtime reduction is deferred to TST-005.

**Future case studies:** extended-range/robustness testing, protocol adapter interoperability and normalized diagnostics, fault injection, closed-loop control and later custom-PCB integration.

A strong case study should show the requirement, design choice, implementation, as-tested configuration, raw evidence, failure investigation, and what changed after testing. The goal is to demonstrate engineering reasoning, embedded C/C++ ability, test methods, and maintainability—not simply a list of features. Existing standards such as MAVLink and Modbus are integration opportunities, not competitors that must be outperformed.

Only describe results as verified when supported by actual tests.
