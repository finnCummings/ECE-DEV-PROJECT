# TST-001 — Wired UART PING/PONG Test Plan

**Project:** FIELDLINK  
**Execution date:** 2026-12-15  
**Status:** Executed — 100/100 automated exchanges PASS; partial-command check remains undocumented  
**Related requirements:** COM-001, COM-002

## Objective

Demonstrate that an Arduino Nano remote node can accept newline-delimited commands through its USB serial connection, recognize exactly `PING`, produce `PONG`, reject invalid or oversized commands, recover after errors and reset, and perform 100 consecutive exchanges with host-observed response time under one second. LoRa and any vehicle motion hardware are excluded.

## Setup

- Arduino Nano USB connection to Windows host, `COM3`, 9600 baud.
- Arduino IDE Serial Monitor for manual checks, set to Newline.
- Python + pySerial for automated checks; close Serial Monitor while the script owns COM3.
- Firmware record: [`tst001_uart.ino`](tst001_uart.ino) (exact original operator-uploaded firmware source (original filename `test_UART_100.ino`); compiled binary and board settings not preserved).
- Test script: [`test_UART_100.py`](test_UART_100.py).
- Raw 100-case data: [`tst001_results.csv`](tst001_results.csv).
- Final results, limits and follow-up: [`test_report.md`](test_report.md).
- Pretest history: [preliminary TX observation](2026-12-15_preliminary_tx_observation.md).

## Procedure and acceptance criteria

| Test | Expected result | 2026-12-15 evidence |
| --- | --- | --- |
| TX / RX smoke check | Readable serial output and echo | Operator observed: PASS |
| Valid command | `PING\n` returns `PONG\n` | PASS |
| Unknown command | `PANG\n` does not yield `PONG`, returns `ERR` | PASS (manual) |
| Oversized input | Input > 15 command bytes rejected with `ERR` once; discard until newline | PASS (manual) |
| Parser resynchronization | Next `PING\n` after oversized input returns `PONG\n` | PASS (manual) |
| Partial command | No response before terminating newline | NOT DOCUMENTED; deliberate test still needed |
| Repeatability | 100/100 complete `PING` exchanges yield `PONG` | PASS (100/100 in attached CSV) |
| Timing | End-to-end response within one second per exchange | PASS for 100 host-timed exchanges (max 13.429 ms) |
| Reset recovery | After USB disconnect/reconnect, valid and invalid commands processed correctly | PASS (operator-reported and monitor screenshot) |

## Important interpretation

Automated timing is round-trip at the Windows host, not independent MCU execution time. The Python test uses `readline().decode(...).strip()`, so it does not independently verify byte-exact response framing. The original operator-uploaded firmware source is now archived; compiled binary, board/processor selection and bootloader settings remain unarchived. All observations and limitations are documented in the linked report.

## Next action

Record a separate partial-command test without newline and record board settings and build details if closing every acceptance criterion formally. Then proceed to a separately controlled LoRa TST-002; do not combine these test claims.
