# Two-Wheel Robot — Embedded C

**Type:** Informal application / learning prototype (not an approved FIELDLINK verification test)  
**First demonstrated:** 2026-12-16  
**Reported status:** Working according to operator; **original uploaded Nano firmware archived**.

## Purpose

Embedded C owns the chassis, motor firmware, sensing and control. [FIELDLINK](../../../FIELDLINK/) provides LoRa transport, command delivery and telemetry. The Arduino sketch is the baseline for future C development.

Demonstrate use of the existing FIELDLINK LoRa command path to control an independent application: a small two-wheel-drive robot through an L298N dual H-bridge motor driver. This application reuses the wireless communications foundation rather than changing the established TST-001–TST-003 results.

## Operator-reported hardware

- Two-wheel chassis with two DC gear motors, wheels, caster, and an L298N motor-driver module.
- Existing Arduino Nano remote node and EBYTE UART LoRa radio.
- Existing remote electronics powered from two series lithium batteries through a 5 V regulator.
- Motor supply subsequently moved to the unregulated battery branch; 5 V regulated logic supply retained and a common ground used.
- The regulator current capability, cell ratings/protection, motor ratings and motor operating electrical limits have not been independently verified.

## Pinout and wiring

See the dedicated [Arduino Nano ↔ EBYTE LoRa ↔ L298N pinout](pinout.md) for signal assignments, power connections, and the D4 AUX reservation. The table below is retained as a quick reference.

## Connections as discussed (verify against actual build)

| Nano | Connected device | Role |
| --- | --- | --- |
| D2 | EBYTE radio TXD | SoftwareSerial RX |
| D3 | EBYTE radio RXD | SoftwareSerial TX (voltage interface per existing FIELDLINK wiring) |
| D4 | EBYTE AUX | Radio AUX connection reported by operator; uploaded sketch does not read AUX |
| D5 | L298N IN1 | Motor A direction |
| D6 | L298N IN2 | Motor A direction |
| D7 | L298N IN3 | Motor B direction |
| D8 | L298N IN4 | Motor B direction |
| D9 | L298N ENA | Motor A enable/PWM |
| D10 | L298N ENB | Motor B enable/PWM |

Motor output terminals connect to the two chassis motors. The motor-supply terminal labeled `12V`/`VS` was planned to use the battery branch, while logic power was planned from the 5 V regulated branch with the L298N onboard regulator-enable jumper removed. **These are conversation-reported connections, not an independently verified schematic.** The L298N's 5 V logic and motor-supply inputs must not be confused.

## Demonstrated behavior (operator reported)

- Both wheels turn simultaneously in the desired forward direction.
- Timed movement commands are supported, e.g., `FWD 10` requests 10 seconds of forward motion followed by automatic stop.
- Requested duration range: **0.1 to 100 seconds**, including fractional seconds.
- Commands: `FWD <seconds>`, `REV <seconds>`, `LEFT <seconds>`, `RIGHT <seconds>`, and `STOP`.
- READY/STANDBY mode integration: `SET,STANDBY` stops and disables motion commands; `SET,READY` starts the startup sequence when transitioning out of standby.
- On power-up in READY, or on a transition to READY from STANDBY, startup sequence: two-second stationary delay, **forward 0.5 s, left 0.5 s, right 0.5 s, reverse 0.5 s**, then stop.
- The startup behavior was designed to be nonblocking, with `STOP` or `SET,STANDBY` able to interrupt movement.
- Operator confirmed: **“EVERYTHING WORKS.”** These are informal functional observations, not a controlled verification campaign.

## Safety and scope limitations

The movement durations implement **open-loop motor timing**, not measured distance, speed or heading. A timed command already accepted by the Nano can continue after RF loss until its local timer completes—potentially up to 100 seconds. `STOP` over the same failed link is not an independent failsafe. Motor-control logic uses the H-bridge enable signals to stop the motors but does not disconnect battery power. The electrical system and battery protection have not been validated.

## Source and media status

- **Original operator-uploaded Nano firmware:** [motor_ctrl.ino](motor_ctrl.ino) — preserved byte-for-byte as supplied (302 lines; SHA-256 `ed7e1e628a81daa0bc4c037c9609460ca88cc8f0acfb9d7bdd1f6bad3eb48464`). The source implements the described nonblocking startup, READY/STANDBY behavior, timed commands and LoRa replies. Its correctness was reported by the operator; it was not independently compiled or regression-tested in this documentation update.
- Ground-side interactive control script: not archived for this application.
- Images/video: not yet archived.
- Wiring diagram: above is a record of discussed connections; not a measured or certified schematic.

## Relationship to FIELDLINK

This is an **application demonstration**, not `TST-004` and not part of the formal verified test sequence. It does not alter [TST-001](../../../FIELDLINK/systems/communications/tests/TST-001_uart/test_report.md), [TST-002](../../../FIELDLINK/systems/communications/tests/TST-002_lora/test_report.md), or [TST-003](../../../FIELDLINK/systems/communications/tests/TST-003_status/test_report.md).
