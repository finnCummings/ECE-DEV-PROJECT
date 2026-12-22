# JZX100 Retractable Dash Display — System Requirements

**Project:** JZX100 Retractable Dash Display  
**Document status:** Draft — Pending Review  
**Revision:** 0.1  
**Date:** 2026-12-22  
**Related architecture:** `architecture.md` (after review)

## 1. System Objective

Build a concealed, hinged motorized LCD dashboard display for the 1996 JZX100 Mark II Grande. Provide configurable, locally rendered engine gauges and optional now-playing information without requiring internet access or modifying the factory ECU or restraints.

## 2. Scope

**In scope:** hinged deploy/stow bench mechanism, motion controller, custom LCD graphics, ESP32 embedded firmware, local Wi-Fi telemetry, read-only ECU protocol evaluation, media metadata integration, fused power distribution, a custom automotive input-protection PCB, modular harnesses and verification.

**Out of scope:** SRS removal, defeat, cover modification or deployment-path obstruction; writing ECU parameters, clearing faults or controlling vehicle systems; replacement of safety-critical factory gauges; Apple Maps and full Apple CarPlay (deferred because additional hardware/software would be required); audio playback implementation (owned by the separate Bluetooth Audio Receiver project). The original inspiration used a passenger airbag cover; the styling and hinged motion are to be reproduced on an independent enclosure or safely assessed non-SRS mounting location.

## 3. Functional Requirements

| ID | Requirement (shall statement) | Verification method | Priority |
| --- | --- | --- | --- |
| SYS-001 | The display shall rotate between stowed and deployed positions in response to a deliberate user command. | Bench deployment demonstration | Must |
| SYS-002 | The display shall show configurable gauges from validated telemetry or a clearly labeled simulation source. | End-to-end display test | Must |
| HWR-001 | The mechanism shall provide defined position feedback at both travel endpoints. | Limit/feedback verification | Must |
| HWR-002 | The motion subsystem shall stop safely upon an obstruction, stall or endpoint detection. | Guarded bench fault tests | Must |
| SWR-001 | The controller shall inhibit unintended motion during startup, reset, communication loss and power restoration. | Fault and power-cycle test | Must |
| SWR-002 | The firmware shall clearly indicate unavailable or stale engine measurements rather than presenting them as live. | Simulated link loss and stale-data tests | Must |
| COM-001 | The ESP32 shall use a local Wi-Fi connection to communicate with a compatible diagnostic interface if confirmed compatible with the ECU. | Bench adapter and read-only vehicle protocol verification | Must |
| COM-002 | The telemetry subsystem shall issue only appropriate read-only diagnostic requests and decode only documented responses. | Protocol trace review and known-value comparison | Must |
| COM-003 | The system should show available song title, artist and playback status from the independent audio system if supported. | Metadata and disconnect demonstration | Should |
| PWR-001 | The master switch shall remove operating power from the controlled branches without a relay in the proposed configuration, subject to current-rating review. | Electrical inspection and load test | Must |
| PWR-002 | All accessory loads shall receive protected, appropriately fused power within their verified ratings. | Design review, branch load and protection tests | Must |
| PWR-003 | The controller shall maintain safe behavior during motor-induced disturbances and supply interruptions. | Integrated power and fault test | Must |
| HWR-003 | The system shall allow service and replacement of independently removable modules. | Inspection | Should |

## 4. Nonfunctional Requirements and Constraints

| ID | Constraint | Acceptance criteria | Verification |
| --- | --- | --- | --- |
| SYS-003 | Occupant safety | Independent mock-up first; no modification or obstruction of SRS, factory controls or driver view, secure enclosure and restrained wiring; qualified professional vehicle fitment assessment required. | Safety review and inspection |
| SYS-004 | Mechanical repeatability | Smooth travel without binding; opening angle, torque/mass, deployment time, cycle count, retention and pinch protection TBD. | Guarded repeated-cycle bench test |
| SYS-005 | Telemetry validity | Supported ECU protocol, PIDs, scaling, units, update rate and freshness timeout TBD; unsupported gauges clearly flagged. | Protocol characterization and reference comparison |
| SWR-003 | Display usability | Readable day/night, adjustable brightness; refresh rate, latency, font sizes and viewing angle TBD; no distracting media interaction while driving. | Display inspection and timing |
| PWR-004 | 5 V rail quality | Provisional 4.75–5.25 V within all component limits; ripple target under 100 mV p-p, audio branch goal under 50 mV p-p under defined conditions; load and measurement bandwidth TBD. | AD3 oscilloscope and load test |
| PWR-005 | Safe electrical installation | Current, inrush, stall current, fuse coordination, switch DC rating, wire gauge, connectors, temperature and automotive transient bounds resolved before installation. No relay assumed; revisit if rating inadequate. | Ratings and harness review |
| PWR-006 | Shutdown | Intentional stow before master power removal; immediate hard cutoff cannot actively retract the display. Power-loss retention and safe recovery TBD. Diagnostic adapter standby draw assessed independently. | Power-loss test |
| SYS-006 | Evidence integrity | Record hardware revisions, firmware commit, raw measurements, test conditions, deviations and limitations. | Documentation inspection |

## 5. Interfaces and Dependencies

The following captures discussed candidate components and requirements, not an approved architecture or BOM.

| Interface | Candidate / owner | Notes |
| --- | --- | --- |
| Display controller | ESP32-S3-DevKitC-1 WROOM-1-N16R8 | 16 MB flash / 8 MB PSRAM candidate; confirm exact board, pinout and LCD bandwidth. Wi-Fi used for ECU link. |
| LCDs | Custom gauge screens | Quantity, screen type, resolution, size, SPI/RGB interface and UI library TBD. |
| Motor/driver | Existing two-wheel robot DC motors and L298N driver | Reuse candidate, not qualified for load; verify supply, motor current including stall, driver loss, torque, gear ratio and holding behavior. Compare with geared actuator or stepper + appropriate driver. No motor is to be connected directly to MCU pins. |
| Endpoint/position | Limit switches or position sensor | Selection TBD. Mechanical stops, hardware-safe motor disable and protected cable routing to be reviewed. |
| Vehicle ECU | MOCATEC Wi-Fi ELM327 v1.5-labeled dongle candidate | Product description is not proof of compatibility. A 1996 Japanese-market JZX100 may use Toyota-specific diagnostics rather than standard OBD-II PIDs; confirm ECU, connector pinout and protocol before connecting. TCP endpoint and adapter behavior TBD. No assumed PID availability. |
| ECU gauge candidates | Validated engine data | RPM, coolant temperature, speed, throttle, load, voltage; boost, oil pressure/temperature and other values only if actually available or independently instrumented. |
| Media | [ESP32 Bluetooth Audio Receiver](../ESP32_BLUETOOTH_AUDIO_RECEIVER/) | Original ESP32-WROOM-32 candidate supports Bluetooth Classic; ESP32-S3 display is not a Classic A2DP receiver. Evaluate AVRCP metadata support and a separate metadata link such as UART or BLE; preserve audio isolation, including across any data link. Audio still goes directly to existing AUX. |
| Vehicle supply | Nominal 12 V accessory power | Discussed main fuse near source, existing automotive 12 V switch (DC current rating unverified), input-protection board, six-circuit ATC/ATO fuse block. Source/ACC method and wiring TBD; diagram to follow approval. |
| Regulated branches | Two PlusRoc PR4A071 12/24 V to 5 V, 5 A max modules | Selected candidate modules. Separate display and audio power; isolation and transient immunity unverified. Non-isolated buck alone does not meet the audio project's isolation requirement; evaluate additional isolated conversion. |
| Motor branch | Separate fused supply | Voltage/current and protection determined from actual motor/driver ratings; do not assume raw vehicle 12 V is acceptable. |
| Input protection | [Dedicated PCB subproject](systems/input_protection_board/) | Reverse battery, overvoltage/transients, inrush/noise and power-path protection; no validated board exists yet. |
| Instrumentation | Digilent Analog Discovery 3 | Bench rail ripple and motor/noise characterization with safe measurement reference; not an automotive surge generator. |

## 6. Requirement Decomposition

| Parent | Supporting requirements | Rationale |
| --- | --- | --- |
| SYS-001 | HWR-001–002, SWR-001, SYS-004, PWR-003/006 | Controlled motion requires known limits and safe fault behavior. |
| SYS-002 | SWR-002–003, COM-001–002, SYS-005 | Valid gauges depend on authenticated data definitions and freshness, not simply successful Wi-Fi connection. |
| PWR-002 | PWR-004–005; input protection board IPB-001–007 | Protection, regulation and wiring must be verified together. |

## 7. Verification and Traceability

All tests are planned, not executed. Detailed procedures follow review.

| Requirements | Test identifier / objective | Status | Evidence |
| --- | --- | --- | --- |
| SYS-002, SWR-002–003 | TST-001 — LCD graphics with simulated data | Not tested | — |
| COM-001–002, SYS-005 | TST-002 — diagnostic adapter compatibility, read-only values and recovery | Not tested | — |
| SYS-001, HWR-001–002, SWR-001, SYS-004 | TST-003 — hinged mock-up motion, limits, obstruction and cycling | Not tested | — |
| COM-003 | TST-004 — media metadata integration | Not tested | — |
| PWR-001–006 | TST-005 — regulated outputs, loads, motor noise, thermal and shutdown behavior; prerequisite: input protection subproject verification | Not tested | — |
| SYS-001–006, HWR-003 | TST-006 — end-to-end bench integration and safe mounting review; separate vehicle validation only after approval | Not tested | — |

## Educational and Evidence Objectives

Embedded C/C++, graphics/UI, Wi-Fi sockets and diagnostic protocols, asynchronous parsing, motor control and state machines, electrical distribution, KiCad PCB development, mechanical design, electrical noise analysis, fault testing and traceable engineering evidence.

## 8. Open Engineering Decisions

- [ ] Confirm precise ECU model, protocol, diagnostic connector, adapter compatibility and actual supported data.
- [ ] Measure desired enclosure envelope away from SRS and select LCDs.
- [ ] Characterize existing motor and L298N; choose suitable motion hardware and safe feedback/retention.
- [ ] Confirm display board revision, programming environment and GPIO budget.
- [ ] Select metadata interface while retaining independent audio and electrical isolation.
- [ ] Measure current budget, switch DC rating, motor stall/inrush, fuse/wire/connector ratings and branch supply requirements.
- [ ] Review input protection requirements and set quantitative automotive transient test profile before PCB design.
- [ ] Define automatic versus manual deploy/stow control, power-loss behavior and acceptance criteria.
- [ ] Confirm diagnostic dongle standby draw; no assumption that master switch controls diagnostic-port power.

## 9. Change Notes

| Date | Revision | Change | Reason |
| --- | --- | --- | --- |
| 2026-12-22 | 0.1 | Initial draft | Capture complete retractable display and child protection board discussion. |

## 10. References

- [Engineering Guide](../../ENGINEERING_GUIDE.md)
- [Input Protection Board requirements](systems/input_protection_board/requirements.md)
- [ESP32 Bluetooth Audio Receiver requirements](../ESP32_BLUETOOTH_AUDIO_RECEIVER/requirements.md)
- [NHTSA air bag safety](https://www.nhtsa.gov/equipment/air-bags)
- [Espressif ESP32-S3 documentation](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/)
