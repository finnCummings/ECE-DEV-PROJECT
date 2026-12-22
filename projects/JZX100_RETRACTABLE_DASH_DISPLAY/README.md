# JZX100 Retractable Dash Display

**Status:** Draft — Pending Review  
**Initiated:** 2026-12-22  
**Vehicle:** 1996 Toyota Mark II Grande (JZX100)

## Objective

Develop an ESP32-powered, motorized hinged display that folds into a dashboard-style enclosure when stowed and rises to present user-programmable LCD gauges when deployed. Integrate read-only engine telemetry and, where feasible, now-playing information from the separate Bluetooth audio receiver.

The inspiration is a concealed pop-up gauge pod using the appearance and rotation of a stock dash cover. The original proposed passenger-airbag-cover location is not an approved installation location: retain the factory supplemental restraint system (SRS), do not modify the airbag cover or obstruct deployment, and use an independent mock-up or a professionally assessed non-SRS location. No installation is authorized by this draft.

## Proposed scope

| Workstream | Intended capability |
| --- | --- |
| Mechanical and motion control | Hinged rotation; evaluate existing two-wheel robot motors and driver versus a suitable geared actuator/stepper; position feedback, travel limits, jam and power-loss behavior. |
| Display and firmware | ESP32-S3 N16R8 candidate; custom LCD gauge graphics and status display; display count, dimensions and interface TBD. |
| Vehicle telemetry | Wi-Fi ELM327 candidate with ESP32 station-mode connection and read-only diagnostics; verify actual JDM ECU protocol and supported data before committing to the adapter. |
| Media display | Optional title/artist/playback information through the separately powered Bluetooth Classic audio project; keep actual audio path independent. No Apple Maps or CarPlay dependency. |
| Power distribution | Existing 12 V master switch, main fuse, central protection, fused distribution and separately regulated branches; evaluate motor supply independently. |
| Input protection PCB | Dedicated subproject to design, characterize and verify a reusable automotive front end before connecting the vehicle electronics. |

## Project records

- [System requirements — draft v0.1](requirements.md)
- [Automotive Input Protection Board — subproject](systems/input_protection_board/)
- [ESP32 Bluetooth Audio Receiver — related independent project](../ESP32_BLUETOOTH_AUDIO_RECEIVER/)
- [Two-wheel robot — candidate hardware source](../EMBEDDED_C/applications/two_wheel_robot/)

## Current focus

Review requirements in accordance with the [Engineering Guide](../../ENGINEERING_GUIDE.md). Bench prototype and measurement first; no firmware, PCB, vehicle installation or test results are claimed. Architecture, CAD, electrical schematics and evidence will be added after review. The input-protection board is a child of this project, not a separate top-level project.
