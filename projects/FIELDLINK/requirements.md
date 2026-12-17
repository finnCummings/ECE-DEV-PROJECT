# FIELDLINK — System Requirements

**Project:** FIELDLINK  
**Status:** Reviewed — Approved Baseline (D03)  
**Revision:** 0.3 (approved; supersedes v0.2)  
**Date:** 2026-10-30  
**Scope:** Communications, protocol adapters, normalized diagnostic model, and test infrastructure; graphical UI deferred

## 1. System Objective

Design, build, and verify a modular **communications, device-integration, and diagnostic test platform**. FIELDLINK shall exchange messages with independent embedded systems, initially over wired UART and bidirectional LoRa, and later interpret supported external protocols through adapters. The purpose is to support fault isolation, meaningful device-health monitoring, repeatable testing, and traceable portfolio evidence.

FIELDLINK is the **complete integration platform**, comprising ground/remote communications components, transport interfaces, protocol adapters, a normalized data model, and diagnostic/test services. A graphical UI remains a deferred FIELDLINK subsystem. External applications and their own control or sensing logic remain independent.

## 2. Scope and System Boundaries

**Within FIELDLINK**
- A documented common interface for commands, telemetry, and diagnostics.
- Pluggable, explicitly supported protocol adapters, initially a custom UART parser; MAVLink and Modbus are future integration targets.
- Normalized records retaining source identity, units/scales, timestamps, validity and freshness, while preserving raw or source-specific diagnostic evidence.
- Diagnostic/test services for link health, device-reported faults, and supported application-specific conditions.
- Ground-station graphical UI (later phase, not a prerequisite).
- Ground-side transceiver and host serial connection.
- Reusable message format, validation, exchange and failure-handling behavior.
- Remote transceiver and documented interface to the external project.
- Verification of individual interfaces and end-to-end behavior.

**Outside FIELDLINK**
- External projects' motor controllers, navigation algorithms, sensors, and application-specific control logic.
- Any other project's internal implementation and safety controller.
- Multi-remote-node operation, until requirements and feasibility are reviewed separately.
- Automatic understanding of unknown or undocumented device data without a protocol definition.
- Claiming that FIELDLINK outperforms existing industry-standard platforms without equivalent measurement evidence.

## 3. Functional Requirements

IDs follow the [Engineering Guide](../../ENGINEERING_GUIDE.md). Each row represents a distinct planned capability. Thresholds marked **TBD** require agreement before being used as pass/fail criteria.

| ID | Requirement | Planned verification |
| --- | --- | --- |
| SYS-001 | The FIELDLINK system shall support bidirectional command and telemetry exchange between the ground station and a remote node over a LoRa link. | TST-002 confirms bidirectional command/response; application telemetry remains to be verified |
| SYS-002 | FIELDLINK shall expose a documented, reusable interface by which different remote project applications can exchange commands and telemetry without modifying the core communications protocol. | Integration demonstration with two application configurations (test TBD) |
| GND-001 | The ground-station UI shall allow an operator to select and connect to a supported serial communications endpoint. | UI functional test (TBD) |
| GND-002 | The ground-station UI shall send defined operator commands and display their responses or error states. | Command/response UI test (TBD) |
| GND-003 | The ground-station UI shall display received telemetry and available connection-status or diagnostic information. | Simulated and live telemetry test (TBD) |
| GND-004 | The ground-station UI shall record received telemetry with timestamps to an exportable file. | File-output inspection and functional test (TBD) |
| COM-001 | The communications subsystem shall receive and interpret defined UART messages. | Wired UART test (TST-001 executed; see traceability) |
| COM-002 | The communications subsystem shall transmit defined UART response messages. | Wired UART test (TST-001 executed; see traceability) |
| COM-003 | The communications protocol shall detect corrupted messages according to a specified integrity check. | Fault injection (TBD) |
| COM-004 | The system shall detect communication loss after a defined timeout and report it to the relevant interface. | Timeout/fault simulation (TBD) |
| RMT-001 | The remote transceiver shall receive valid FIELDLINK commands and make the decoded command available through a documented project interface. | Remote interface integration test (TBD) |
| RMT-002 | The remote transceiver shall accept project-supplied telemetry through the documented interface and transmit it toward the ground station. | Remote telemetry integration test (TBD) |

### v0.3 requirements — approved scope; verification pending

These requirements were added in revision v0.3 and accepted as part of the **current scope baseline** under D03 on 2026-12-16. Approval establishes intended behavior, **not** implemented or verified capability:

| ID | Requirement | Planned verification |
| --- | --- | --- |
| SYS-003 | FIELDLINK shall normalize measurements from at least two distinct supported device interfaces into a common representation retaining device identity, field meaning, scaling, timestamp, and validity. | Two-adapter integration test (planned) |
| SYS-004 | FIELDLINK shall permit addition of a supported device protocol adapter without changing the core diagnostic processing logic. | Adapter swap/code inspection and regression test (planned) |
| DIA-001 | FIELDLINK shall record communication failures including invalid packets, sequence gaps when supported by the protocol, and communication timeouts, distinguishing observed symptoms from inferred causes. | Controlled fault injection (planned) |
| DIA-002 | FIELDLINK shall evaluate documented device-health or application-specific conditions against configured diagnostic rules, and preserve the supporting observations. | Fault simulation and evidence review (planned) |
| ADP-001 | Each supported adapter shall identify its source protocol/schema version and reject or explicitly label unsupported message definitions. | Compatibility/negative test (planned) |

**Note:** Prefixes `GND` and `RMT` identify the ground-station and remote-node subsystems, respectively. They are local project conventions, not external standards.

## 4. Interfaces and Dependencies

| Interface | Connected components | Technology / format | Decisions pending |
| --- | --- | --- | --- |
| Protocol adapter to normalization | Supported input protocol ↔ common records | Versioned adapter contract (TBD) | Field maps, units, validation, raw evidence |
| Normalization to diagnostics | Common records ↔ diagnostic engine | Typed events/measurements (TBD) | Fault codes, freshness, clock provenance |
| UI to host communications service | Desktop UI ↔ serial/packet-handling software | Internal application interface (deferred) | Command API, status/error model |
| Host to ground transceiver | PC ↔ USB/UART interface | Serial | Port selection, baud rate, message framing |
| Wireless link | Ground ↔ remote LoRa transceiver | LoRa radio | Module settings, rate, channel/frequency, link behavior |
| Remote to external project | Remote node ↔ target MCU/application | Documented interface (TBD) | Electrical levels, connectors, command/telemetry schema |
| Logging | UI ↔ file system | Timestamped CSV for tabular telemetry (proposed) | Timestamp source, units, metadata, filenames |

**As tested in TST-001:** Arduino Nano attached by USB to Windows COM3 at 9600 baud, with Python/pySerial as the automated test harness. Future radio-integration candidates are EBYTE E32-900T20D modules and a CP2102-class serial adapter; an Uno R4 WiFi was an earlier MCU candidate. The LoRa bill of materials is **not finalized**. Verify electrical compatibility and operating requirements against datasheets before wiring.

## 5. Nonfunctional Requirements and Constraints

- Separate transport, protocol decoding, normalized data, diagnostic logic, and application behavior; defer GUI implementation.
- Prefer existing protocol parsers for MAVLink or Modbus when those integrations are implemented; avoid wrapping full protocols without a demonstrated need.
- Treat unsupported schemas as unknown, rather than guessing field meanings or inventing diagnoses.
- Provide clear diagnostics suitable for isolating failures at the serial, RF, and application boundaries.
- Define a message timeout and report stale/disconnected status; precise timeout **TBD**.
- Ensure remote equipment independently enforces safety-critical behavior if commands stop arriving; the UI alone is not a safety interlock.
- Define measurable packet-delivery, latency, and data-integrity criteria before corresponding tests; thresholds **TBD**.
- Begin with a wired UART verification before adding wireless integration.
- Keep firmware and software revisions, hardware configuration, and test evidence traceable.

## 6. Requirement Hierarchy

`SYS-001` is an **end-to-end** requirement. UART tests against `COM-001` and `COM-002` provide supporting evidence but cannot by themselves prove wireless operation. `GND` and `RMT` requirements contribute to the end-to-end system as distinct subsystems.

The FIELDLINK ground-station UI is **not a separate project**. Its UI is a deferred subsystem; UI-specific design documentation will be added when UI work becomes active, while this file remains the master requirements document.

## 7. Preliminary Verification Traceability

| Requirement | Test | Status | Evidence |
| --- | --- | --- | --- |
| COM-001 | TST-001 — UART command reception | **CLOSED — 100/100 wired complete command processing; partial-input isolation not evidenced on TST-001 hardware** | [Report](systems/communications/tests/TST-001_uart/test_report.md) · [CSV](systems/communications/tests/TST-001_uart/tst001_results.csv) |
| COM-002 | TST-001 — UART response transmission | **CLOSED — passed for tested wired responses** | [Report](systems/communications/tests/TST-001_uart/test_report.md) · [Python harness](systems/communications/tests/TST-001_uart/test_UART_100.py) |
| SYS-001 | TST-002 — LoRa end-to-end exchange | **Partially verified:** 100/100 wireless PING/PONG plus manual partial-command/recovery PASS; application telemetry and RF conditions not tested | [Report](systems/communications/tests/TST-002_lora/test_report.md) · [CSV](systems/communications/tests/TST-002_lora/tst002_results.csv) |
| TST-003 status prototype | One-shot console/serial-monitor status exchange (not a standalone v0.3 requirement) | **Manual functional PASS:** state-dependent READY/STANDBY, ACK state changes, and ground-side two-second NO SIGNAL timeout. Does not verify full GUI, transport-fault diagnostics, or actual health. | [Report](systems/communications/tests/TST-003_status/test_report.md) · [Original sources](systems/communications/tests/TST-003_status/sysStatus_test.ino) |
| COM-004 (partial prototype evidence) | TST-004 continuous poll and power-cycle recovery | **Partially demonstrated:** a ground-side two-second response timeout flagged no reply during deliberate remote power-off, then displayed READY after restoration. Does not verify a finalized communication-loss threshold or robust diagnosis under all faults. | [TST-004 report](systems/communications/tests/TST-004_monitoring/test_report.md) |
| GND-001–GND-004 | UI tests (IDs TBD) | Not tested as graphical UI requirements; TST-003/TST-004 use Python CLI only | — |
| RMT-001–RMT-002 | Remote-node integration tests (IDs TBD) | Not tested | — |
| SYS-002, COM-003 | Tests TBD | Not tested as requirement-level capabilities | — |
| SYS-003, SYS-004, DIA-001, DIA-002, ADP-001 | Adapter/diagnostics verification TBD; approved v0.3 scope | Not tested | — |

The test ID `TST-001` is distinct from requirements such as `COM-001`. **TST-001 is closed and will not be reopened.** Its untested wired-only partial-message criterion remains a documented limitation. The equivalent three-step parser sequence was later manually verified using TST-002 LoRa hardware and counts only as TST-002 evidence. [Details](systems/communications/tests/TST-002_lora/test_report.md).

## 8. Planned Development Sequence

1. **D03 approved 2026-12-16:** Review and accept requirements v0.3 and the logical architecture baseline.
2. Define detailed electrical interfaces, wire formats, protocol boundaries, and module contracts as future design work within that baseline.
3. **Executed 2026-12-15:** Basic wired UART PING/PONG on Arduino Nano with 100/100 automated exchanges and manual recovery observations; any missing build metadata and untested wired-only criteria are retained as historical limitations, not active tasks.
4. **Executed 2026-12-16:** Integrated two LoRa radios with ground-side CP2102 and remote Arduino Nano; 100/100 bidirectional command/response exchanges recorded. Manual no-newline/invalid-concatenation/next-command recovery also passed. Complete radio configuration and application telemetry remain future work.
5. **Executed 2026-12-16:** TST-003 demonstrated remote software READY/STANDBY state, `SET` acknowledgments, state-dependent PING behavior and host-side two-second NO SIGNAL indication, manually verified; not a complete `COM-004` loss-detection diagnostic or telemetry stream.
6. **Executed 2026-12-16:** TST-004 continuous polling observed READY, STANDBY, NO SIGNAL and automatic recovery after power restoration; introduced canonical `FIELDLINK READY` startup event and change-only output, but did not reduce RF poll traffic.
7. **Planned:** TST-005 event-driven READY/STANDBY reporting and lower-rate ground liveness polling; no test outcomes recorded.
8. Normalize telemetry from at least two supported data sources and develop testable diagnostic rules.
9. Add an established-protocol adapter (Modbus first, MAVLink later) when justified, verifying raw and normalized data.
10. Verify failure handling, test reporting, and reuse with independent projects.
11. Develop the ground-station graphical UI only after the foundations work.

Remaining items are a planned sequence, not a record of completed implementation. UI and firmware modules may be developed in parallel once their interface is agreed.

## 9. Open Engineering Decisions

- [ ] Normalized-record schema, timestamp origin and freshness rules
- [ ] Adapter ABI/API, supported versions, and error reporting
- [ ] Initial communication fault classification and device diagnostic rules
- [ ] Modbus/MAVLink adapter value relative to implementation complexity
- [ ] Ground station UI framework and supported operating systems (deferred)
- [x] TST-001 wired USB UART port and baud rate documented (COM3, 9600); exact board variant and independent framing/electrical confirmation remain open
- [ ] RF configuration and operational/environmental constraints
- [ ] Protocol version, addressing, data integrity, retries, and acknowledgment format
- [ ] Remote project interface and power arrangement
- [ ] Meaningful latency, packet-delivery, and communication-loss thresholds
- [ ] Telemetry schema, timestamps, and logging format
- [ ] Which requirements can be demonstrated with simulation before hardware integration

## 10. Change Notes

| Date | Revision | Change | Reason |
| --- | --- | --- | --- |
| 2026-10-30 | 0.1 | Initial FIELDLINK requirements draft | Establish starting system capabilities |
| 2026-10-30 | 0.2 | Consolidate UI, ground transceiver, and remote node under FIELDLINK | Align one system baseline with subsystem boundaries |
| 2026-11-19 | 0.3 draft | Shift long-term objective to integration, normalized diagnostics, and test evidence | Preserve foundational UART/LoRa learning while leveraging existing standards |
| 2026-12-16 | 0.3 approved (D03) | Owner approved D03 architecture and revised FIELDLINK scope | Establish current reviewed requirements baseline; detailed interfaces and tests remain pending |
| 2026-12-16 | Verification record only | Added TST-003 manual remote-state/one-shot timeout evidence | No requirements revision; demonstrated functionality is narrower than full health/telemetry/GUI requirements |
| 2026-12-16 | Verification record only | Added TST-004 manual continual polling, recovery and startup event evidence; TST-005 proposed | No revision to requirements v0.3, nor claim of verified telemetry, RF efficiency or formal diagnostic robustness |

**Review record:** The owner explicitly approved **D03** on 2026-12-16. This marks v0.3 requirements and the D03 conceptual architecture as the active FIELDLINK scope/design baseline (superseding v0.2); it does **not** approve undocumented low-level designs or demonstrate that untested requirements are met. TST-001 UART was executed separately on 2026-12-15; its specific evidence is linked above. Wireless **PING/PONG** operation has since been demonstrated by TST-002 (see traceability); telemetry, range, adapter, normalization, and diagnostic capabilities remain unverified.
