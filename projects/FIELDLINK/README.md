# FIELDLINK — Modular Communications and Diagnostics Platform

**Status:** D03 approved — architecture and requirements v0.3 baselined; TST-001 closed (100/100 wired), TST-002 100/100 LoRa, TST-003 manual remote-state monitoring PASS; TST-004 continuous monitoring and reboot recovery manual PASS; TST-005 heartbeat implementation operator-tested; full TST-005 ongoing; adapter/diagnostics stages future  
**Project type:** Reusable embedded communications, interoperability, diagnostics, and test platform

## Mission

Design, build, and verify a **modular communications and diagnostic test platform** that connects independent embedded systems, translates supported protocol data through adapters, normalizes telemetry, diagnoses faults, and preserves test evidence. **UART and bidirectional LoRa are the first learning and verification stages**, not the entire long-term purpose.

FIELDLINK is designed to be **project agnostic**: a sensor payload or future engineering system can expose information through a documented adapter without rewriting the central diagnostic logic. MAVLink and Modbus are candidate *future protocol adapters*, not standards we intend to replace.

## Engineering objectives

1. Implement a basic command/response exchange over wired UART.
2. Develop a clear message framing and command/telemetry interface.
3. Integrate bidirectional communication using LoRa UART radio modules.
4. Add message validation, error handling, communication timeout behavior, and test evidence.
5. Demonstrate sensor telemetry, then normalize typed measurements with identity, units, timing, and validity metadata.
6. Build diagnostics for link faults, device-reported health, and rule-based application symptoms; verify them through fault injection.
7. Demonstrate reuse by adding a second protocol/device adapter without changing the core diagnostic engine.
8. Evaluate Modbus and MAVLink adapters after the baseline is verified. Consider multiple remote nodes and a graphical UI only when they serve a justified need.

## Key design principles

- **Project agnostic:** Payload or motor-control logic stays in the application, not the communications layer.
- **Protocol interoperability:** Decoding adapters translate known formats; the shared diagnostic model is independent of any specific protocol.
- **Evidence first:** Preserve native message context and raw test records; never claim to know the cause of a fault from insufficient evidence.
- **Modular:** Hardware, protocol, ground-station software, and project application can evolve separately.
- **Reliable and testable:** Specify measurable behavior and keep raw test evidence.
- **Maintainable:** Clear wiring, straightforward debugging, and replaceable components.
- **Safe failures:** Remote control integrations must account for stale or lost commands.

## Operator interface

FIELDLINK encompasses ground and remote transport, protocol adapters, normalized records, and diagnostic/test services. A graphical operator UI is a **deferred subsystem**, not required to begin embedded development. External applications remain independent projects.

The [requirements](requirements.md) are at **approved v0.3 baseline** following D03 owner approval on 2026-12-16. The revised scope includes future interoperability and diagnostics, not claims of completed implementation. See [architecture.md](architecture.md) for the conceptual integration design.

## Initial development hardware

**Actual TST-001 hardware:** Arduino Nano connected to Windows laptop via USB serial (COM3, 9600 baud). Python/pySerial was an automated test harness, not a graphical interface. The exact operator-uploaded Arduino source, executed Python script and CSV are archived; board/bootloader configuration and compiled binary were not captured. TST-001 is **closed without rerun**.

**Actual TST-002 reported hardware:** two EBYTE E32-900T20D LoRa modules with antennas, ground-side CP2102 USB-to-UART cable enumerated as COM4, Arduino Nano remote node with SoftwareSerial D2/D3, breadboard with regulated 5 V and an operator-built 5 V-to-3.3 V divider on Nano TX. A wireless bench PING/PONG path was demonstrated; the exact operator-supplied firmware and Python source are now archived. RF configuration, module power-current limits, separation and build settings remain insufficiently documented. Other Arduino boards, including Uno R4 WiFi, were earlier candidates.

## Current development priority

**TST-001 executed (2026-12-15):** The Nano correctly responded to 100 of 100 automated `PING` exchanges. Manual checks demonstrated normal `PONG` responses, `ERR` for invalid/oversized commands, recovery after malformed input and reset/reconnect. Read the [formal report](systems/communications/tests/TST-001_uart/test_report.md), [raw data](systems/communications/tests/TST-001_uart/tst001_results.csv), [test script](systems/communications/tests/TST-001_uart/test_UART_100.py) and [original Arduino firmware](systems/communications/tests/TST-001_uart/tst001_uart.ino).

**TST-001 final disposition — CLOSED:** 100/100 wired test passed and source/data archived. The wired partial-command check, byte-exact framing and build settings were not separately captured. They remain transparently recorded historical limitations, **not additional TST-001 tasks**. A related parser check subsequently passed in TST-002 on different hardware.

**TST-002 executed (2026-12-16):** [LoRa test report](systems/communications/tests/TST-002_lora/test_report.md) and [raw results](systems/communications/tests/TST-002_lora/tst002_results.csv) document 100/100 bidirectional exchanges, with a 482.49 ms mean host-observed round trip. Invalid-command rejection, wireless startup message and restart/reconnect were operator-confirmed. Partial-command buffering/recovery also passed manually: `PING` without newline → no response; next `PING\n` → `ERR`; next `PING\n` → `PONG`. Exact source files are archived; RF configuration, application telemetry and range remain unverified.

**TST-003 executed (2026-12-16):** [Remote status monitoring report](systems/communications/tests/TST-003_status/test_report.md) — operator-confirmed READY/STANDBY state changes using `SET,STANDBY` and `SET,READY`, READY `PING`→`PONG`, STANDBY `PING`→`PING`, and one-shot Python `STATUS` reporting READY, STANDBY or NO SIGNAL after a two-second timeout. Original [Arduino source](systems/communications/tests/TST-003_status/sysStatus_test.ino) and [Python script](systems/communications/tests/TST-003_status/test_status.py) archived. READY/STANDBY are simulated states; NO SIGNAL is a missing response, not verified power loss. No automated TST-003 reliability campaign.

**TST-004 executed (2026-12-16; CLOSED):** [Continuous-status test report](systems/communications/tests/TST-004_monitoring/test_report.md) documents repeated READY, deliberate power-off NO SIGNAL, automatic power-restoration recovery, separate STANDBY recognition, change-only console output and standardized `FIELDLINK READY` startup event. Exact [initial monitor](systems/communications/tests/TST-004_monitoring/test_monitor.py) and [change-only monitor](systems/communications/tests/TST-004_monitoring/test_002_monitor.py) uploaded sources archived. No repeated-RF-traffic reduction demonstrated; [TST-004 Nano source variant](systems/communications/tests/TST-004_monitoring/tst004_remote.ino) archived based on operator confirmation that the only change from TST-003 was the standardized startup announcement (not separately uploaded as a binary-identical file).

**TST-005 underway (2026-12-16):** [Protocol efficiency and message correlation plan](systems/communications/tests/TST-005_event_status/test_plan.md) and [session report](systems/communications/tests/TST-005_event_status/test_report.md). Operator reported 8/8 PASS manual Nano commands for HB/ACK 0–255 and invalid inputs plus PING/STATUS regression, and PASS for Python connection, two missed heartbeats → NO SIGNAL, power restoration recovery, and 255→0 rollover. [Nano reference firmware](systems/communications/tests/TST-005_event_status/tst005_remote.ino) and [Python reference monitor](systems/communications/tests/TST-005_event_status/tst005_heartbeat.py) archived; byte-exact executed copies and raw logs not supplied. **Overall TST-005 remains IN PROGRESS**: stale ACK injection, unsolicited READY/STANDBY events and reconciliation, timed/traffic comparison still pending; no RF efficiency claim.

**Next (future session):** Begin with deliberate stale/mismatched ACK injection to verify rejection, then add event-based READY/STANDBY transitions and state reconciliation while retaining heartbeat supervision. Record radio settings and compare actual message/byte counts against TST-004 without claiming untested performance. Deep register-level UART/SPI/I²C work belongs in [Embedded Protocol Lab](../EMBEDDED_PROTOCOL_LAB/) and need not block FIELDLINK. Keep the GUI deferred; D03 approval is a scope baseline, not a blanket verification claim.

**Hardware development strategy:** Assemble an attractive and serviceable module-based prototype as interfaces are verified, with soldered headers/connectors, accessible test points, good strain relief and a practical enclosure. Begin KiCad schematic capture early based on measured/verified wiring; delay a custom PCB until hardware requirements stabilize. The platform's unique integration, diagnostic and protocol behavior can mature primarily in software, but future electrical and interface constraints still require deliberate design decisions. See the [TST-001 design reflection](systems/communications/tests/TST-001_uart/README.md).

## Informal application demonstrations

**[Two-wheel robot](../EMBEDDED_C/applications/two_wheel_robot/)** — operator-reported working LoRa control of a two-motor L298N chassis, with timed directional commands, READY/STANDBY motor gating, and automatic movement sequence. This is an **Embedded C application** using FIELDLINK for wireless commands and telemetry. The demonstration is separate from formal FIELDLINK tests. [Exact operator-uploaded Nano firmware](../EMBEDDED_C/applications/two_wheel_robot/motor_ctrl.ino) is archived; electrical limits and wireless-loss failsafe behavior are not validated.

## Architecture and requirements review (D03)

**Approved 2026-12-16:** The owner accepted D03's logical architecture and requirements v0.3 as the current design/scope baseline. Detailed electrical interfaces and protocol schemas remain open engineering decisions, and successful wired UART testing alone does **not** verify the wireless end-to-end architecture. TST-002 now verifies a basic bidirectional RF PING/PONG loop, but application telemetry and broader end-to-end requirements still require testing.

## Roadmap

| Phase | Scope | Status |
| --- | --- | --- |
| 1 | Wired UART PING/PONG; test plan, original firmware and evidence | **CLOSED — 100/100 PASS**; known historical evidence limits documented, no rerun planned |
| 2 | [Two-way LoRa PING/PONG](systems/communications/tests/TST-002_lora/test_report.md) over ground/remote transceivers | **100/100 PASS**, manual partial-input/recovery PASS; RF characterization and telemetry remain future work |
| 3 | [TST-003 remote status monitoring](systems/communications/tests/TST-003_status/test_report.md) with state controls, ACK, ground-side timeout display | **PASS — manual functional demonstration**; source archived; no stress/repeatability measurements |
| 4 | [TST-004 continuous status monitoring](systems/communications/tests/TST-004_monitoring/test_report.md) and startup event identification | **CLOSED — manual functional PASS**, uploaded Python scripts archived; RF poll traffic not reduced |
| 5 | [TST-005 sequenced heartbeat / event-driven state / traffic comparison](systems/communications/tests/TST-005_event_status/test_plan.md) | **IN PROGRESS — operator-reported heartbeat bench PASS**, stale-ACK/event/reconciliation/traffic work pending |
| Later | CRC/content integrity, retries, robust diagnostic logic and fault injection beyond TST-005 sequence correlation | Planned |
| 4 | Sensor telemetry, normalization, timestamps/units, and logging | Planned |
| 5 | Second project-specific adapter and common diagnostic engine | Planned |
| 6 | Modbus integration, then MAVLink, using established decoders | Future |
| Hardware prototype | Module mounting, soldered connections, labeled wiring, KiCad schematic and enclosure | Planned alongside LoRa bring-up, once electrical interfaces are verified |
| 7 | Graphical UI, custom PCB revision, and optional multi-node support where justified | Deferred |

Follow the [Engineering Guide](../../ENGINEERING_GUIDE.md) and use the [documentation templates](../../templates/) for records.
