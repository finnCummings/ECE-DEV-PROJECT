# TST-001 — Preliminary Serial Transmission Record

**Project:** FIELDLINK  
**Test ID:** TST-001  
**Date reported:** 2026-12-15  
**Test stage:** Setup / TX smoke check only  
**Status:** Preliminary observation recorded — **full TST-001 NOT COMPLETE**  
**Related requirements:** COM-001, COM-002 (not yet verified)  
**Operator:** Finn Cummings

## Objective

Confirm that the Arduino Nano intended for the **remote-node side** can be programmed and send serial text to a PC using its temporary USB development connection. This does not test the final ground-side USB-to-UART adapter or the LoRa wireless link.

## As-Reported Configuration

| Item | Value |
| --- | --- |
| Controller | Arduino Nano (exact variant / processor TBD) |
| Intended role | Remote-node controller |
| Development transport | Nano USB serial connection to laptop |
| Firmware | [`tst001_uart.ino`](tst001_uart.ino), reconstructed from the user-provided code with `setup()` corrected |
| Configured baud rate | 9600 |
| UART framing / port / OS / IDE version | Not recorded |
| LoRa / CP2102 hardware | Not connected for this check |
| OSOYOO car | Separate platform, not part of this test |
| Measurement instruments | Arduino Serial Monitor; no independent timing instrument reported |

## Observation (Operator-Reported)

The user confirmed seeing `FIELDLINK READY` in the Serial Monitor after flashing firmware to an Arduino Nano. This indicates the development board could execute firmware and send readable output to the laptop at the selected monitor settings.

The screenshot of the earlier editor code used a function named `Initialize()`. The operator later reported working output following guidance to use the Arduino-required `setup()`. The committed sketch uses `setup()`, but the exact compiled/uploaded bytes and compiler settings have **not been independently captured**.

## Results and Evidence

| Check | Observation | Assessment |
| --- | --- | --- |
| Upload and boot | Successful execution inferred from serial output | Observed by operator; no upload log archived |
| Nano → computer text TX | `FIELDLINK READY` visible in Serial Monitor | Preliminary pass, observation only |
| Computer → Nano RX | Not attempted | **Not tested** |
| Valid `PING\n` → `PONG\n` | Not attempted | **Not tested** |
| Invalid/partial command behavior | Not attempted | **Not tested** |
| 100 valid exchanges | Not attempted | **Not tested** |
| Response time < 1 s | Not measured | **Inconclusive** |
| Restart/reconnect recovery | Not attempted | **Not tested** |

**Raw evidence:** No serial transcript, device photo, build log, or timing capture has yet been saved to the repository. This record preserves the operator's reported observation; it should not be used to claim formal verification of COM-001 or COM-002.

## Interpretation

This smoke check supports proceeding to receive-side code development. It does **not** demonstrate two-way UART communication, command parsing, LoRa communication, or application diagnostics.

## Next Steps

- [ ] Capture exact Arduino Nano variant, board/processor/bootloader settings, serial port, and firmware Git commit.
- [ ] Save a dated Serial Monitor transcript or screenshot with a repeatable setup.
- [ ] Write and test serial byte echo using `Serial.available()`, `Serial.read()`, and `Serial.write()`.
- [ ] Implement buffered newline-terminated `PING` → `PONG` processing with bounded input.
- [ ] Execute and record all [TST-001 acceptance criteria](test_plan.md); complete a formal test report.
