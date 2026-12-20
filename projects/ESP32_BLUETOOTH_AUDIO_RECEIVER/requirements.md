# ESP32 Bluetooth Audio Receiver — System Requirements

**Project:** ESP32 Bluetooth Audio Receiver  
**Document status:** Draft — Pending Review  
**Revision:** 0.1  
**Date:** 2026-12-20  
**Related architecture:** `architecture.md` (when created after review)

## 1. System Objective

Provide convenient, automatically reconnecting wireless music playback through the existing AUX input of a Toyota JZX100 Mark II, with low audible noise and no permanent modification to the stereo or factory wiring.

## 2. Scope

**In scope:** Bluetooth Classic A2DP stereo reception, embedded C/ESP-IDF, automatic reconnection and pairing persistence, I²S/DAC integration, line-level analog output, ignition-switched power, electrical protection, ground-loop and alternator-whine mitigation, modular prototype and repeatable verification. Optional AVRCP media controls and later custom KiCad PCB.

**Out of scope:** Replacing the head unit or speaker amplifier, direct speaker driving, FM transmission, Wi-Fi/cloud streaming, cellular connectivity, and hands-free telephony in the initial revision.

## 3. Functional Requirements

| Requirement ID | Requirement (shall statement) | Verification method | Priority |
| --- | --- | --- | --- |
| SYS-001 | The receiver shall play stereo music from a compatible paired phone through the existing vehicle AUX input without internet access. | End-to-end offline audio test | Must |
| COM-001 | The receiver shall support Bluetooth Classic A2DP sink operation. | Pairing and streaming test | Must |
| COM-002 | The receiver shall reconnect automatically to an available previously paired phone after ignition power-on without manual pairing. | Repeated power-cycle test | Must |
| COM-003 | The receiver shall attempt recovery after an unexpected Bluetooth disconnection. | Deliberate link-loss and recovery test | Must |
| SWR-001 | The firmware shall retain pairing information across power cycles and provide a deliberate method to clear it. | Bond persistence and reset test | Must |
| SWR-002 | The receiver shall suppress audible startup, shutdown and disconnect transients. | Recorded audio and listening test | Must |
| HWR-001 | The receiver shall provide stereo analog line-level output compatible with the existing AUX input. | Signal level, channel and distortion test | Must |
| HWR-002 | The receiver shall provide an accessible programming/recovery interface. | Flash and recovery demonstration | Must |
| PWR-001 | The receiver shall operate from a fused ignition-switched vehicle supply and cease drawing operating power when the accessory circuit is off. | Power-cycle and key-off current measurement | Must |
| PWR-002 | The power interface shall protect downstream electronics from expected vehicle supply transients and reverse polarity; exact applicable voltage/time limits TBD. | Ratings review and controlled bench test | Must |
| PWR-003 | The receiver shall avoid a second conductive ground-return path through its power supply or enclosure when the AUX cable is connected. | Isolation and installation inspection; continuity test with AUX disconnected and power off | Must |
| COM-004 | The receiver should support AVRCP media control if a useful control interface is selected. | Media control demonstration | Should |

## 4. Nonfunctional Requirements and Constraints

| Requirement ID | Constraint or performance requirement | Acceptance criteria | Verification |
| --- | --- | --- | --- |
| SYS-002 | Automatic reconnection timing | Proposed target: within 3 s from stable accessory power to audio-ready connection with an available previously paired phone; repeat count and success threshold TBD | Timed power-cycle trials |
| SYS-003 | Audio noise | No audible engine-speed-correlated whine at normal listening settings under defined vehicle conditions; quantitative noise floor and FFT comparison criteria TBD | Baseline and in-vehicle listening/measurement |
| HWR-003 | Reversible installation | No permanent stereo or factory harness modification; compact secured enclosure, dimensions TBD | Installation inspection |
| HWR-004 | Digital stereo audio | Support 44.1 and 48 kHz source formats where negotiated; no claim of lossless Bluetooth audio | Format and streaming test |
| PWR-004 | Supply stability and cranking behavior | Rails remain within selected component ratings; if ACC is interrupted during cranking, resume automatically when power returns. Hold-up requirement TBD. | Controlled supply interruption and load testing |
| PWR-005 | Thermal and electrical safety | No exposed conductive parts or unsafe heating; fuse, wire ratings and environmental limits TBD before in-vehicle use | Design review and controlled load inspection |
| SYS-004 | Cost and maintainability | Initial electronics estimate $33–48; actual BOM and enclosure/installation costs TBD; use modular and serviceable prototype parts | BOM and inspection |
| SYS-005 | Evidence integrity | Record as-tested configuration, firmware revision, measurements, conditions and limitations; no verified claims without evidence | Documentation review |

## 5. Interfaces and Dependencies

| Interface / dependency | Connected system | Type / protocol | Notes |
| --- | --- | --- | --- |
| Phone | iPhone / compatible Android phone | Bluetooth Classic A2DP | Existing phone and OS behavior influence timing; AVRCP optional |
| MCU | Original ESP32-WROOM-32E candidate | Bluetooth Classic / I²S | S3/C3 BLE-only variants do not provide conventional Classic A2DP; confirm module revision |
| DAC | PCM5102A breakout candidate | I²S, stereo analog | Verify module supply, format settings, line output level and AUX compatibility |
| Stereo | Existing JZX100 AUX input | 3.5 mm stereo analog (connector to confirm) | Stereo retains volume control and speaker amplification |
| Vehicle power | Ignition ACC and return | Nominal 12 V DC | Fused, protected and isolated supply candidate; characterize actual input range and rail/current needs |
| Programming | Development computer | USB/UART | Avoid bridging isolated ground by connecting grounded test/programming equipment during operational tests |
| Test equipment | Digilent Analog Discovery 3 | Oscilloscope / FFT | Characterize rail ripple, analog noise and audio signal; verify safe measurement reference |

Proposed noise mitigation: galvanically isolated DC/DC power, appropriate filtering/decoupling, short shielded AUX cable and nonconductive enclosure. Do not bond the isolated secondary to chassis separately from AUX. Compare against baseline; an audio transformer ground-loop isolator is a fallback, not a mandatory component.

## 6. Requirement Decomposition

| Parent requirement | Supporting requirement(s) | Rationale |
| --- | --- | --- |
| SYS-001 | COM-001–003, SWR-001, HWR-001, PWR-001 | End-to-end playback requires verified communications, output and power integration. |
| SYS-002 | COM-002, SWR-001, PWR-004 | Fast reconnection depends on boot, persisted bonding, phone behavior and power stability. |
| SYS-003 | SWR-002, HWR-001, PWR-002–004 | Clean audio requires verification of grounding, conducted noise, output and supply transitions. |

## 7. Verification and Traceability

Proposed test identifiers for review; detailed test procedures and acceptance criteria will be established after approval. All tests are **Not tested**.

| Requirements | Test / verification ID | Status | Evidence link |
| --- | --- | --- | --- |
| COM-001, SWR-001 | TST-001 — Bluetooth pairing, bonding and audio reception | Not tested | — |
| HWR-001–002, HWR-004 | TST-002 — I²S and DAC output | Not tested | — |
| COM-002–003, SYS-002, SWR-001–002 | TST-003 — automatic reconnection, timing and muting | Not tested | — |
| PWR-001–005, SYS-003 | TST-004 — supply stability and audio-noise comparison | Not tested | — |
| SYS-001–005, HWR-003, COM-004 if implemented | TST-005 — reversible vehicle integration and validation | Not tested | — |

TST-004 comparison concept: non-isolated supply baseline, non-isolated with LC filter, isolated supply, and isolated with filtering. Use AD3 measurements and FFT, with matched audio settings and traffic; record configuration, noise floor, spectral peaks and test limits. Bench validation and protection review precede vehicle tests. In-vehicle measurements with engine off, idling and controlled RPM while safely parked; avoid introducing a test-equipment ground loop.

## Educational and Evidence Objectives

Embedded C, ESP-IDF, Bluetooth Classic profiles, I²S, digital/analog audio, DACs, automotive power conditioning, galvanic isolation, EMI troubleshooting, FFT measurement, test engineering and eventual schematic/PCB capture. Preserve source, as-tested wiring, BOM, raw measurements, failure investigations and decision rationale.

## 8. Open Engineering Decisions

- [ ] Confirm AUX connector and input voltage/impedance, switched power and safe installation location.
- [ ] Select suitably rated isolated supply, input protection, fuse and wire ratings; validate output current, ripple, thermal margin and isolation.
- [ ] Confirm ESP32 board and PCM5102A breakout ratings, audio level and pin assignments.
- [ ] Establish reconnect timing sample size, audio noise thresholds, startup/shutdown pop criteria and cranking behavior.
- [ ] Evaluate optional AVRCP controls, pairing/reset access and mechanical packaging.
- [ ] Establish actual BOM and budget; decide whether a custom PCB is worthwhile after prototype verification.

## 9. Change Notes

| Date | Revision | Change | Reason |
| --- | --- | --- | --- |
| 2026-12-20 | 0.1 | Initial draft | Capture existing AUX integration, instant reconnection and alternator-whine prevention goals. |

## 10. References

- [Engineering Guide](../../ENGINEERING_GUIDE.md)
- [Espressif Bluetooth audio capabilities](https://docs.espressif.com/projects/esp-adf/en/latest/solution-center/bluetooth-audio.html)
- [TI PCM5102A datasheet](https://www.ti.com/lit/ds/symlink/pcm5102a.pdf)
- [TI Ground Loop Break Circuits and Their Operation](https://www.ti.com/lit/an/sloa143/sloa143.pdf)
