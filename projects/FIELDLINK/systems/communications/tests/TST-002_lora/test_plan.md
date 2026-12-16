# TST-002 — Bidirectional LoRa PING/PONG Test Plan

**Project:** FIELDLINK  
**Test ID:** TST-002  
**Status:** Executed 2026-12-16 — 100/100 wireless PING/PONG plus manual incomplete-command/recovery PASS; RF characterization remains open  
**Opened:** 2026-12-15  
**Related requirements:** SYS-001; supporting COM-001 and COM-002 (wired UART baseline only)

## Purpose

Extend [TST-001 wired UART](../TST-001_uart/test_report.md) to a wireless, bidirectional ground-to-remote link without adding telemetry, robot motion, GUI, diagnostic engine, or unrelated protocol features. Keep the existing newline-delimited `PING` -> `PONG` interaction as an isolated RF baseline.

## Proposed system topology

```text
Windows PC
   | USB serial
Ground USB-to-UART converter (CP2102-class candidate)
   | TTL UART TX/RX + ground (levels to verify)
Ground EBYTE E32-900T20D LoRa radio (+ suitable antenna)
   | configured wireless link
Remote EBYTE E32-900T20D LoRa radio (+ suitable antenna)
   | TTL UART TX/RX + ground (levels to verify)
Remote Arduino Nano
   | UART command parser
 PING -> PONG
```

**As-tested:** The user confirmed the two-radio connection and a working ground-to-remote PING/PONG exchange over RF. Ground COM4 uses the CP2102 cable; remote Arduino Nano uses SoftwareSerial D2/D3 with a measured 5 V-to-3.3 V TX divider. See the [test report](test_report.md). The laptop requires no extra ground-side Arduino.

## Phase 0 — Equipment and safety gate (post-test evidence review)

- [x] User physically confirmed two E32-900T20D modules, antennas, CP2102 USB-UART adapter, remote Nano, breadboard and power.
- [ ] Photograph module labels and determine hardware revisions and matching manufacturer manual for each.
- [ ] Verify **VCC voltage and peak TX current**, including USB/UART adapter regulator capacity and Nano supply limitations.
- [x] User built divider and reported DC measurement of 5 V input / ~3.3 V output on Nano-to-radio TX path; **full signal-integrity characterization remains open**.
- [ ] Verify common ground, crossed TX-to-RX, M0/M1 mode pin states, AUX status behavior, and safe wiring with power OFF.
- [ ] Fit compatible antennas **before RF transmission**.
- [ ] Confirm matching RF region/frequency, channel, air rate, UART rate, packet/addressing mode, FEC/power settings and applicable operating constraints. Avoid assuming module defaults match.
- [ ] Keep transmit power low and test nearby on a bench first; comply with local RF requirements.
- [ ] Record actual part numbers, board settings, power/wiring, as-installed firmware revisions and test date.

**Reference (manufacturer product description):** https://www.cdebyte.com/products/E32-900T20D/2 . Specifications differ across product revisions; use the datasheet for the exact labels physically supplied.

## Phase 1 — Single-radio UART sanity checks

1. Verify the selected USB-to-UART adapter enumerates in Windows and supports the correct UART electrical levels.
2. With power and logic levels checked, connect and inspect one radio, including its mode pins and AUX behavior.
3. Read or record device radio parameters by its documented configuration procedure; do not change settings blindly.
4. Repeat for the second radio and confirm compatible configurations.
5. Preserve logs and actual pin map.

## Phase 2 — First wireless message

1. Connect the ground radio to the verified USB-to-UART adapter and the remote radio to the Nano UART (or approved equivalent).
2. Confirm neither module is transmitting without an antenna and both are in their documented normal operating mode.
3. Send one newline-terminated `PING` through the **ground radio**, and verify `PONG` returns through **the remote radio** and ground UART.
4. Reject unknown commands (`PANG` -> `ERR`), then verify a new `PING` succeeds.
5. Record radio configuration, firmware, port, timestamp, exact data and any errors.

## Phase 3 — Reliability and recovery

1. Automate 100 consecutive `PING` / `PONG` exchanges **over RF**, keeping per-trial results and round-trip timing.
2. Evaluate connection/reset recovery after power cycling one endpoint at a time, then restoring the configured link.
3. Record any missing/wrong/timeout replies, and distinguish UART/USB failures from possible RF failures.
4. Create `test_report.md` only with actually observed results and attach immutable dated raw CSV.

## Acceptance criteria and as-executed status

| Requirement | Proposed threshold | Verification |
| --- | --- | --- |
| Bidirectional link | `PING\n` through radios yields `PONG\n` back at ground station | End-to-end command/response |
| Invalid command handling | `PANG\n` must not produce `PONG` | Manual negative check |
| Repetition | 100 correct responses in 100 complete exchanges at recorded distance/config | Script + raw CSV |
| Timing | Establish measured round-trip distribution and record outliers; RF timeout threshold TBD before formal test | Host timestamps |
| Restart recovery | Link responds correctly after endpoint restart and reinitialization | Manual controlled restart |
| Power/signal compatibility | Supplies and UART levels comply with selected datasheets | Partially captured: 5 V to ~3.3 V divider measured; full datasheet/power verification outstanding |
| Parser partial-command recovery | No response without newline; concatenated command rejected; next valid command accepted | **PASS — operator-reported manual three-step check** |

**Scope boundary:** A successful TST-002 will support a specific LoRa bidirectional-command demonstration, not establish generalized telemetry, full protocol interoperability, radio range guarantees, or all system requirements.

## Learning and architecture decision

TST-001 used Arduino `Serial` abstractions. Before flashing TST-002 firmware, decide whether to retain them for transport isolation or rewrite the Nano UART driver as a focused register-level embedded C learning step. **Do not expand either choice into a larger redesign.**

## Results and status history

- 2026-12-15: Draft test plan created after successful TST-001.
- 2026-12-16: Operator reported successful RF PING/PONG, startup message over RF, invalid-command rejection, and reset/reconnect recovery.
- 2026-12-16: Uploaded [100-trial CSV](tst002_results.csv) confirms 100/100 `PONG` responses, mean 482.487 ms, max 493.071 ms; see [formal report](test_report.md).
- Original source files were supplied and committed on 2026-12-16: [Arduino Nano code](tst002_lora.ino) (uploaded as `UART_LoRa_tst.ino`) and [Python test code](test_lora_100.py) (uploaded as `test_LoRa_100.py`). The firmware uses a **32-byte command buffer (31-character maximum)**, rather than the earlier reconstructed 16-byte buffer.
- 2026-12-16 supplemental manual parser verification: send `PING` with no newline → no response; then send `PING\n` → `ERR` (buffered `PINGPING`); then send fresh `PING\n` → `PONG`. **PASS**, operator reported, no raw transcript. See [test report](test_report.md).
- Remaining open items: board compile/settings and correspondence to flashed binary; RF channel/air rate, range and power-current conditions; application telemetry; byte-exact response framing. No further partial-message test is required to close the reported TST-002 manual criterion.
