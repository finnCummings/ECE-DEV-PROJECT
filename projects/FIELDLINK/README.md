# FIELDLINK — Modular Communications and Diagnostics Platform

**Status:** D03 approved — architecture and requirements v0.3 baselined; TST-001 tested; LoRa and adapter/diagnostics stages planned  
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

**Actual TST-001 hardware:** Arduino Nano connected to a Windows laptop via USB serial (COM3, 9600 baud). The Python pySerial script was used **only as a repeatable test harness**, not as a graphical operator interface. The precise Nano processor/bootloader configuration and exact flashed firmware bytes were not captured.

**Planned TST-002 equipment:** two EBYTE E32-900T20D UART LoRa modules, a ground-side CP2102-class USB-to-UART interface and the remote Arduino Nano, subject to verification. Other Arduino boards, including Uno R4 WiFi, were earlier candidates, not the TST-001 test article. Validate module supply, voltage/logic compatibility, pin assignments, antennas, frequency and operating configuration before wiring.

## Current development priority

**TST-001 executed (2026-12-15):** The Nano correctly responded to 100 of 100 automated `PING` exchanges. Manual checks demonstrated normal `PONG` responses, `ERR` for invalid/oversized commands, recovery after malformed input and reset/reconnect. Read the [formal report](systems/communications/tests/TST-001_uart/test_report.md), [raw data](systems/communications/tests/TST-001_uart/tst001_results.csv), [test script](systems/communications/tests/TST-001_uart/test_UART_100.py) and [UART firmware reconstruction](systems/communications/tests/TST-001_uart/tst001_uart.ino).

**Remaining TST-001 archival gap:** Verify a fragmented command deliberately without newline and archive an exact copy of the sketch actually flashed; the committed firmware is explicitly labeled reconstructed.

**Next:** Continue TST-002 LoRa bring-up using verified electrical connections and appropriate existing libraries. Deep register-level UART/SPI/I²C work belongs in the separate [Embedded Protocol Lab](../EMBEDDED_PROTOCOL_LAB/) and must not block FIELDLINK milestones. Bidirectional LoRa is **not yet demonstrated**. Keep the graphical UI deferred; D03's approved v0.3 scope does not imply its features are implemented.

**Hardware development strategy:** Assemble an attractive and serviceable module-based prototype as interfaces are verified, with soldered headers/connectors, accessible test points, good strain relief and a practical enclosure. Begin KiCad schematic capture early based on measured/verified wiring; delay a custom PCB until hardware requirements stabilize. The platform's unique integration, diagnostic and protocol behavior can mature primarily in software, but future electrical and interface constraints still require deliberate design decisions. See the [TST-001 design reflection](systems/communications/tests/TST-001_uart/README.md).

## Architecture and requirements review (D03)

**Approved 2026-12-16:** The owner accepted D03's logical architecture and requirements v0.3 as the current design/scope baseline. Detailed electrical interfaces and protocol schemas remain open engineering decisions, and successful wired UART testing does **not** verify the wireless end-to-end architecture.

## Roadmap

| Phase | Scope | Status |
| --- | --- | --- |
| 1 | Wired UART PING/PONG; test plan, firmware and evidence | Executed; 100/100 logged passes; two evidence/archival details outstanding |
| 2 | [Two-way LoRa PING/PONG](systems/communications/tests/TST-002_lora/test_plan.md) over ground/remote transceivers | Draft test plan opened; hardware verification pending |
| 3 | Message integrity, ACKs, timeouts, reliability diagnostics and fault injection | Planned |
| 4 | Sensor telemetry, normalization, timestamps/units, and logging | Planned |
| 5 | Second project-specific adapter and common diagnostic engine | Planned |
| 6 | Modbus integration, then MAVLink, using established decoders | Future |
| Hardware prototype | Module mounting, soldered connections, labeled wiring, KiCad schematic and enclosure | Planned alongside LoRa bring-up, once electrical interfaces are verified |
| 7 | Graphical UI, custom PCB revision, and optional multi-node support where justified | Deferred |

Follow the [Engineering Guide](../../ENGINEERING_GUIDE.md) and use the [documentation templates](../../templates/) for records.
