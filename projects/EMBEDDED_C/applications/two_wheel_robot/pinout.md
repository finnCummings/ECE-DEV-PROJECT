# Two-Wheel Robot — Arduino Nano / FIELDLINK Pinout

**Application:** Embedded C two-wheel robot using FIELDLINK for wireless communication  
**Recorded:** 2026-12-16  
**Sources:** Operator-confirmed wiring decisions in project conversation and [uploaded `motor_ctrl.ino`](motor_ctrl.ino). Motor firmware pins are verifiable in the source; the EBYTE AUX connection at D4 is reported by the operator, not used by the current sketch.

## Arduino Nano connections

| Nano pin | Connection | Function | Notes |
| --- | --- | --- | --- |
| D2 | EBYTE TXD | LoRa UART receive (SoftwareSerial RX) | `SoftwareSerial lora(2, 3)` |
| D3 | EBYTE RXD | LoRa UART transmit (SoftwareSerial TX) | Existing Nano TX-to-radio RX voltage divider retained |
| D4 | EBYTE AUX | LoRa module auxiliary / busy status | Operator-reported physical connection; **not read in the uploaded motor firmware** |
| D5 | L298N IN1 | Motor A direction input 1 | Firmware `IN1` |
| D6 | L298N IN2 | Motor A direction input 2 | Firmware `IN2` |
| D7 | L298N IN3 | Motor B direction input 1 | Firmware `IN3` |
| D8 | L298N IN4 | Motor B direction input 2 | Firmware `IN4` |
| D9 | L298N ENA | Motor A PWM enable / speed | Remove ENA onboard enable jumper for Arduino control |
| D10 | L298N ENB | Motor B PWM enable / speed | Remove ENB onboard enable jumper for Arduino control |
| 5V | Regulator regulated 5 V output | Nano logic power | Existing battery-powered FIELDLINK arrangement |
| GND | Common ground | Electrical reference | Shared among Nano, radio, L298N, battery and regulator |

**D0/D1 are not allocated here.** Motor A and Motor B labels refer to the L298N channels; which side of the chassis each channel drives has not been captured as a measured wiring diagram.

## L298N motor and power wiring

| Connection | Source / destination | Notes |
| --- | --- | --- |
| L298N OUT1 / OUT2 | One DC gear motor (Motor A) | Direction set by IN1 / IN2 |
| L298N OUT3 / OUT4 | Other DC gear motor (Motor B) | Direction set by IN3 / IN4 |
| L298N `12V` / `VS` | Positive of 2-series-cell lithium battery pack, **unregulated** | Marked 12V but it is the motor-supply input; actual pack approx. 7.4 V nominal, up to 8.4 V if standard Li-ion cells |
| L298N `GND` | Battery negative / common ground | Must share reference with Nano |
| L298N `5V` | Regulated 5 V logic supply, **only with correct onboard jumper arrangement** | Standard L298N modules require `5V-EN` regulator jumper **removed** when externally feeding logic 5 V |
| Nano + LoRa supply | Existing regulated 5 V rail | Motor load should not flow through Nano 5 V pin |

**Power caveats:** This records the wiring approach discussed and reported to work, **not** a full electrical inspection. Regulator and battery current ratings, protection circuit, exact motor electrical ratings, module jumper position, reverse polarity protections and stall behavior remain unverified. Confirm module labeling and power-off wiring before altering the setup. The L298N has substantial voltage drop and can run hot.

## Corresponding firmware behavior

- Motor input pin constants and PWM outputs: [`motor_ctrl.ino`](motor_ctrl.ino).
- `driveMotors(true,true)` runs both motors in the direction established as forward by the operator.
- `motorSpeed = 180` sets PWM duty for the enable channels on D9 and D10.
- READY permits timed motor commands; STANDBY stops motors and rejects movement.
- On entry to READY from STANDBY, the motor sequence runs forward/left/right/reverse for 0.5 s each after a 2 s stationary interval.
- Motor commands use a local movement duration (0.1–100 s). No wireless-loss deadman timeout exists in the archived motor firmware; motors can continue for the remainder of a previously accepted duration if the LoRa link is lost.

This pinout describes the **informal robot application only**, not a revision to formal TST-001, TST-002 or TST-003 configurations.
