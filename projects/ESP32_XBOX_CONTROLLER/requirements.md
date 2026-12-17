# ESP32 Xbox Controller — System Requirements

**Project:** ESP32 Xbox Controller  
**Document status:** Draft — Pending Review  
**Revision:** 0.1  
**Date:** 2026-12-17

## 1. System Objective
Develop an offline-capable, reusable human-machine interface for compatible embedded systems and computers. The receiving system owns actuation, stabilization and independent safe response to communication loss.

## 2. Scope
In scope: ESP32-S3 embedded C/ESP-IDF, original Xbox input hardware, local Wi-Fi, BLE, USB, configurable profiles, diagnostics, RF and power characterization, and eventual custom KiCad bottom PCB. Out of scope: onboard display/menu, LoRa, ESP-NOW, cloud services, custom battery charging, major shell modifications and development of the aircraft itself.

## 3. Functional Requirements

| ID | Requirement | Verification method | Priority |
| --- | --- | --- | --- |
| SYS-001 | Operate without internet or cellular service. | Offline end-to-end test | Must |
| SYS-002 | Interoperate with compatible non-Espressif hardware using documented interfaces. | Cross-platform demonstration | Must |
| HWR-001 | Retain original shell and factory controls. | Inspection and input test | Must |
| HWR-002 | Retain factory top PCB and replace bottom processing board, subject to characterization. | Fit and interface inspection | Must |
| HWR-003 | Read all four joystick axes, two analog triggers, ABXY, D-pad, bumpers, stick clicks, center and pairing buttons. | Input sweep | Must |
| HWR-004 | Use illuminated Xbox button for power control and status feedback. | Power cycle and indication test | Must |
| HWR-005 | Provide hardware boot/reset recovery and electrical test points. | Inspection and recovery test | Must |
| PWR-001 | Reuse existing rechargeable Xbox battery packs after compatibility verification; charge externally. | Pack characterization and runtime test | Must |
| PWR-002 | Maintain valid supply rails during wireless operation and USB connection. | Load transient and source isolation test | Must |
| COM-001 | Support bidirectional local Wi-Fi using standard IP protocols (UDP/TCP). | Offline exchange | Must |
| COM-002 | Support BLE HID and custom GATT with compatible hosts. | Interoperability test | Must |
| COM-003 | Flash and debug via the original USB-C port without disassembly. | Flash and recovery test | Must |
| COM-004 | Support configuration via USB and optional wired HID. | Configuration test | Must for configuration |
| COM-005 | Evaluate two removable 2.4 GHz antennas and switched Wi-Fi diversity against one antenna. | Comparative RF test | Must |
| SWR-001 | Normalize/calibrate analog inputs and debounce digital inputs. | Bench input test | Must |
| SWR-002 | Store configurable device profiles and mappings in nonvolatile memory. | Power-cycle test | Must |
| SWR-003 | Document versioned custom protocol with device identity, sequence/freshness, validation and authentication. | Protocol review and invalid-message tests | Must |
| SWR-004 | Report connection faults and recover from firmware lockup using watchdog facilities. | Fault injection | Must |
| SYS-003 | Demonstrate independent receiver-side connection-loss handling before moving-system operation. | Restrained ground validation | Must |
| HWR-006 | Preserve optional vibration feedback if power and space permit. | Fit and load test | Should |

## 4. Constraints

| ID | Constraint | Acceptance criteria | Verification |
| --- | --- | --- | --- |
| HWR-007 | Minimal enclosure modification | At most two antenna mounting holes and minor clearance work; drill/Dremel only | Inspection |
| PWR-003 | Prevent USB/battery backfeed and overvoltage | Within verified ratings in all power states | Analysis and test |
| COM-006 | RF characterization | Document range, latency, packet loss and orientation; thresholds TBD before tests | Controlled RF tests |
| SWR-005 | Maintainability | C firmware separates inputs, profile manager and transport modules; reusable receiver library | Code review |
| SYS-004 | Evidence-based claims | Record test configuration, raw evidence and limitations | Review |

## 5. Interfaces and Dependencies

| Interface | Proposed implementation | Verification needed |
| --- | --- | --- |
| Factory board connection | J3, reported 14-pin connector | Exact revision, pinout, mating part |
| Digital inputs | Factory PCAL6416A I²C expander and direct GPIO | Mappings and logic voltages |
| Analog inputs | Original potentiometers and Hall trigger sensors | Actual voltage ranges and calibration |
| USB | Factory connector to ESP32-S3 native USB | Data routing, power isolation, recovery |
| Power | Existing battery packs, factory latch, additional regulation if needed | Chemistry, voltage, terminals, rail capacity; XBX-NRF does not establish Play & Charge compatibility |
| RF | Two included removable antennas, 50-ohm path, SPDT switch candidate | Fit, antenna compatibility, certification, switching loss; BLE diversity not assumed |
| Wi-Fi/BLE | Standard networking and HID/GATT | Receiver support and security |

### Proposed configurable profile
Left stick: vertical velocity/yaw; right stick: pitch/roll; right middle: takeoff; left middle: status; lower middle: land/return home; A: arm/confirm; B: cancel; X: mode; Y: hold. D-pad, bumpers, triggers and stick clicks remain configurable. Consequential actions require deliberate confirmation and receiver interlocks. Profile is conceptual, not flight-validated.

## 6. Requirement Decomposition
SYS-001 and SYS-002 depend on COM-001–004, SWR-002–003 and verified power operation. SYS-003 depends on connection monitoring and independent receiver-side safety; controller bench tests alone do not verify it.

## 7. Verification and Traceability
All requirements are **Not tested**. Planned verification areas: donor mechanical and electrical characterization, input interface, power/USB, Wi-Fi/BLE interoperability, configuration persistence, antenna comparison, ground vehicle integration and final PCB fit. Formal test IDs and acceptance criteria will be assigned after review; no test results exist.

## Educational and Evidence Objectives
Embedded C, I²C, ADC calibration, USB, IP networking, BLE, RF characterization, power management, reverse engineering, KiCad and repeatable test engineering. Preserve teardown photographs, measurements, configuration records and design decisions.

## 8. Open Engineering Decisions
- Confirm donor model (1914 assumed), PCB revision, connector and mechanical clearance.
- Characterize battery packs and factory regulator before connecting the ESP32.
- Verify original USB data lines and hardware recovery access.
- Select RF switch, compare antenna configurations and verify RF compliance before modification.
- Verify reference project licensing before incorporating its files.
- Determine optional motor feedback, external ADC, test points and pairing/LED behaviors.
- Establish numerical acceptance thresholds and development BOM; approximate budget $125.

## 9. Change Notes
| Date | Revision | Change |
| --- | --- | --- |
| 2026-12-17 | 0.1 | Initial requirements draft; incorporates USB-only configuration and existing battery packs. |

## 10. References
- [Engineering Guide](../../ENGINEERING_GUIDE.md)
- [XBX-NRF repository](https://github.com/zuidec/xbx-nrf) — reference, not an independently validated ESP32 Xbox Controller implementation.
