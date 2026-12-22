# ECE Development Project

**Electrical Engineering · Applied Learning · Living Technical Portfolio**

## Mission

I am developing practical, transferable engineering skills alongside my Electrical Engineering studies at North Carolina State University. My aim is to turn classroom knowledge into **working, tested systems** and demonstrate my understanding of the engineering process through reproducible evidence.

This repository is both my engineering workspace and a public portfolio of what I define, design, build, test, troubleshoot, improve, and learn.

## Engineering Philosophy

> **Design it simply. Build it correctly. Test it rigorously. Expect it to break. Make it easy to fix.**

My experience maintaining F-15 aircraft in the U.S. Air Force taught me to value reliability, maintainability, fault isolation, and the technician who has to troubleshoot equipment when it fails.

The engineering cycle here is **define → design → build → test → analyze → improve**. A failure is useful when it is documented, investigated, and translated into a better design.

## Skills I Am Building

- **Embedded development:** C/C++, microcontrollers, UART, peripheral integration, interrupt-driven design, and eventually custom KiCad PCBs.
- **Communications:** bidirectional links, framing, reliability, diagnostics, and integration with established protocols.
- **Controls and automation:** sensors, motor control, feedback, PID, and autonomous behaviors in future prototypes.
- **Test engineering:** requirements, repeatable experiments, fault injection, instrumentation, data analysis, and verification reports.
- **Engineering judgment:** modular design, trade studies, safe failure states, serviceability, and configuration management.

## Projects

| Project | Objective | Status |
| --- | --- | --- |
| **[FIELDLINK](projects/FIELDLINK/)** | Develop a reusable **communications, integration, and diagnostic test platform** that connects diverse embedded devices through protocol adapters, normalizes telemetry, and produces traceable evidence. Begin with wired UART and bidirectional LoRa; evaluate Modbus and MAVLink adapters later. | D03 approved; requirements v0.3 baselined; TST-001 wired UART CLOSED (100/100); TST-002 bidirectional LoRa PING/PONG PASS (100/100); TST-003 wireless status monitoring manual PASS; TST-004 continuous monitoring, power-cycle recovery and startup-event detection manual PASS; TST-005 event-based RF-traffic reduction planned |
| **[Protocol Training](projects/PROTOCOL_TRAINING/)** | Study UART, SPI, I²C, GPIO/interrupts, timers, ADC, registers, datapaths, and embedded C through theory modules while FIELDLINK provides the practical implementation and verification. | Theory requirements v0.2 approved; modules underway only when individually completed |
| **[Embedded C](projects/EMBEDDED_C/)** | Prepare for ECE 306 through C exercises and bench testing of MSP430FR2355 peripherals, motor control and communications. | TST-001 planned |
| **[ESP32 Xbox Controller](projects/ESP32_XBOX_CONTROLLER/)** | Develop a reusable ESP32-S3 controller using retained Xbox input hardware, offline Wi-Fi, Bluetooth LE and USB configuration, with antenna diversity evaluation and a custom replacement PCB. | Requirements v0.1 draft — pending review; no tests executed |
| **[ESP32 Bluetooth Audio Receiver](projects/ESP32_BLUETOOTH_AUDIO_RECEIVER/)** | Develop an automatically reconnecting Bluetooth Classic stereo AUX receiver for a JZX100 Mark II, with isolated automotive power and alternator-whine mitigation. | Requirements v0.1 draft — pending review; no tests executed |
| **[JZX100 Retractable Dash Display](projects/JZX100_RETRACTABLE_DASH_DISPLAY/)** | Build a motorized hinged LCD gauge display for the JZX100 Mark II with read-only ECU telemetry, optional media metadata, fused power distribution and a dedicated automotive input-protection PCB subproject. | Requirements v0.1 draft — pending review; no tests executed |

The [portfolio](portfolio/) will present compact, evidence-backed case studies linked to actual engineering work—not just project descriptions.

**Embedded C application using FIELDLINK:** [Two-wheel robot](projects/EMBEDDED_C/applications/two_wheel_robot/) — operator-reported working LoRa timed motor commands and READY/STANDBY integration. This application is separate from formal FIELDLINK tests; [original Nano firmware](projects/EMBEDDED_C/applications/two_wheel_robot/motor_ctrl.ino) is archived.

## FIELDLINK: Why Build It?

Existing protocols such as **MAVLink** and **Modbus** are useful standards, not competitors that FIELDLINK must replace. The long-term goal is to connect supported protocols through **adapters**, preserve source-specific information, and expose a common device-health and diagnostic model for experiments across different projects.

The differentiator to test is **reusability, troubleshooting, and verification**. Comparative superiority, packet delivery rate, and reliability must be demonstrated rather than assumed.

A graphical ground-station UI is **deferred** until the communications and diagnostics foundations work. Early experiments use embedded C/C++, a serial monitor, and existing hardware; Python is not a prerequisite.

## Current Focus

1. **TST-001 (executed 2026-12-15; CLOSED):** Wired Nano UART PING/PONG [100/100 automated passes](projects/FIELDLINK/systems/communications/tests/TST-001_uart/test_report.md), manual error handling and recovery; actual executed Arduino/Python sources and raw CSV archived. Incomplete original build metadata, byte-exact framing and a wired partial-command check remain *historical evidence limitations*, not active tasks. **No TST-001 rerun planned.**
2. **D03 (approved 2026-12-16):** FIELDLINK architecture and requirements v0.3 reviewed and accepted as the current scope baseline; implementation details and verification remain separate.
3. **TST-002 (executed 2026-12-16):** [Bidirectional LoRa PING/PONG](projects/FIELDLINK/systems/communications/tests/TST-002_lora/test_report.md) — 100/100 recorded round trips (mean 482.49 ms); manual wireless startup, invalid-command handling, reset/reconnect and partial-command/recovery sequence PASS. Original firmware and Python scripts archived; detailed RF configuration and range remain uncharacterized.
4. **TST-003 (executed 2026-12-16):** [Remote status monitoring](projects/FIELDLINK/systems/communications/tests/TST-003_status/test_report.md) — operator-confirmed READY/STANDBY transitions, state-dependent PING behavior, and ground-side NO SIGNAL on two-second timeout. [Exact Nano firmware](projects/FIELDLINK/systems/communications/tests/TST-003_status/sysStatus_test.ino) and [one-shot Python script](projects/FIELDLINK/systems/communications/tests/TST-003_status/test_status.py) archived. No TST-003 automated reliability dataset.
5. **TST-004 (executed 2026-12-16; CLOSED):** [Continuous remote status monitoring](projects/FIELDLINK/systems/communications/tests/TST-004_monitoring/test_report.md), manual loss/recovery and STANDBY observations, change-only reporting and canonical `FIELDLINK READY` startup event. Exact uploaded Python files archived; the final changed Nano firmware was not uploaded.
6. **TST-005 (planned):** [Event-based status and low-rate liveness polling](projects/FIELDLINK/systems/communications/tests/TST-005_event_status/test_plan.md) to actually reduce redundant LoRa messages; no test results yet.
7. Defer packet-integrity guarantees, normalized records, additional adapters and GUI until corresponding foundations and requirements are ready.

FIELDLINK prioritizes a working, modular, attractive hardware prototype during the current development phase; low-level protocol learning proceeds independently in [Protocol Training](projects/PROTOCOL_TRAINING/). Physical design can begin with tested modules and schematics before custom PCB requirements are finalized.

See the [FIELDLINK architecture](projects/FIELDLINK/architecture.md), [Engineering Guide](ENGINEERING_GUIDE.md), and [documentation templates](templates/).

**Project status is evidence-based. No planned FIELDLINK feature is represented as tested or verified without supporting records.**
