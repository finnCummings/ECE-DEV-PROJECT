# TST-001 — Wired UART Command/Response Test Report

**Project:** FIELDLINK  
**Test ID:** TST-001  
**Test execution:** 2026-12-15 (operator reported)  
**Test article:** Arduino Nano (exact MCU/bootloader variant not confirmed)  
**Status:** **CLOSED — wired functional and automated checks PASS (100/100); partial-command isolation not independently evidenced on this setup**  
**Scope:** Wired USB serial only; no LoRa/radio link tested

## Objective

Verify bounded newline-delimited UART command parsing on the remote-node prototype: valid `PING\n` returns `PONG\n`; invalid or oversized messages do not become false commands; verify repeatability, basic reset/reconnect recovery, and a proposed one-second end-to-end timing limit.

## As-tested configuration

| Item | Value / evidence |
| --- | --- |
| Controller | Arduino Nano, remotely attached to PC by USB |
| Host | Windows laptop; VS Code/PowerShell; Python and pySerial |
| Port | `COM3` as specified in executed Python script |
| Baud | 9600 |
| Line format | Newline-terminated commands and responses; conventional 8N1 assumed but not separately measured |
| Firmware | [`tst001_uart.ino`](tst001_uart.ino), **exact original operator-uploaded source** (uploaded as `test_UART_100.ino`, preserved here under the stable repository filename); original binary/build artifact unavailable |
| Host test | [`test_UART_100.py`](test_UART_100.py), user-uploaded source |
| Raw outcomes | [`tst001_results.csv`](tst001_results.csv), user-uploaded file (100 original rows) |
| Exact bootloader, cable, build options | Not captured |

## Test results

| Check | Evidence | Assessment |
| --- | --- | --- |
| Outbound serial TX | Earlier `FIELDLINK READY` smoke check | PASS — operator observation |
| Bidirectional echo | User repeatedly confirmed byte echo | PASS — operator observation |
| `PING` → `PONG` | Manual tests plus automated CSV | PASS |
| Invalid command → `ERR` | Manual `PANG` and other invalid inputs reported | PASS — operator observation |
| Oversized input rejection | Operator tested a long command and saw `ERR` only | PASS — operator observation |
| Recovery after malformed input | Subsequent `PING` returned `PONG` | PASS — operator observation |
| 100 consecutive command exchanges | 100 rows; `PONG` in every row; `Pass=True` in all rows | **PASS (100/100)** |
| End-to-end response time < 1 s | All 100 host-measured round trips < 1000 ms | **PASS for automated exchanges** |
| Reset/reconnect recovery | Operator reported USB disconnect/reconnect; monitor displayed `PONG`, `ERR`, `PONG` | PASS — operator observation |
| Partial command produces no response until newline | No separately recorded test of fragmented `PING` | **NOT DOCUMENTED / NOT VERIFIED** |

### Automated data analysis

100 trials; **100 pass**, **0 fail**, **100% observed success**. Every logged response was `PONG`.

- Minimum observed round trip: **12.128 ms**
- Mean: **12.55504 ms**
- Median: **12.4365 ms**
- Maximum: **13.429 ms**

Timing is measured using Python `time.perf_counter()` from immediately before host `arduino.write(b"PING\n")` until after `readline()` completes, thus includes host, USB/serial transport and scheduling—not isolated MCU processing latency. The `timeout=1` read setting is not itself evidence of device timing; actual CSV timestamps support the timing claim for these trials. `strip()` removes line endings and other surrounding whitespace before checking `PONG`, so the automated CSV verifies response text but **does not independently prove exact newline-only framing**. The tested firmware constructs `PONG\n`, and manual Serial Monitor observations are consistent with that behavior.

This is an observed 100/100 result in one test run; it is **not** a statistical guarantee of future 100% reliability under other configurations or loads.

## Operator-observed recovery transcript

The user provided an Arduino Serial Monitor screenshot with approximately these displayed entries:

```text
18:39:02.393 -> PONG
18:39:04.487 -> ERR
18:39:07.277 -> PONG
```

This supports the reported post-reconnect valid/invalid/valid sequence; original screenshot was in the conversation rather than committed as a repository file.

## Deviations and limitations

1. No formal independent timing instrumentation or logic-analyzer capture.
2. The original operator-supplied firmware file is now archived as [`tst001_uart.ino`](tst001_uart.ino), matching the uploaded `test_UART_100.ino` byte-for-byte. The compiled binary, bootloader choice and IDE build settings are not archived, so bit-for-bit binary reproducibility is not established.
3. Partial-message behavior was not separately demonstrated on the TST-001 wired setup. The later TST-002 LoRa test demonstrated the same parser behavior using separate hardware; these results must not be conflated.
4. 8N1 is an expected software configuration; electrical waveform characteristics were not independently measured.
5. This test confirms USB serial parsing on a Nano, **not** the future ground-station USB-UART adapter or LoRa hardware.

## Final disposition — CLOSED (no rerun planned)

TST-001 is accepted as the historical wired UART baseline. It produced 100/100 successful automated PING/PONG exchanges and manually observed invalid/oversized-command handling and reset/reconnect recovery. The exact operator-supplied firmware source, executed Python test file, and 100-trial CSV are archived.

**Known historical limitations:** no separately recorded partial-without-newline test on TST-001's USB hardware, no byte-exact UART framing capture, and incomplete board/processor build metadata and reset screenshot archival. These limitations are documented **without reopening or rerunning TST-001**.

**Related later evidence:** On 2026-12-16, TST-002 over LoRa was manually tested: `PING` with no newline → silence; next `PING\\n` → `ERR`; next `PING\\n` → `PONG`. See the [TST-002 report](../TST-002_lora/test_report.md). This supports the shared parser's design but is not retroactively counted as a wired TST-001 test. Future validation belongs to TST-002 or new test IDs.
