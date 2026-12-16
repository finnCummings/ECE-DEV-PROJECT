# TST-002 — Bidirectional LoRa PING/PONG Test Report

**Project:** FIELDLINK  
**Test ID:** TST-002  
**Execution date:** 2026-12-16 (operator reported)  
**Status:** **PASS for 100/100 observed bidirectional PING/PONG exchanges**, manual invalid-command, partial-command recovery, and reboot/reconnect observations; configuration partially captured  
**Related:** [test plan](test_plan.md), [TST-001 baseline](../TST-001_uart/test_report.md)

## Objective

Extend the wired USB-UART command/response baseline to a laptop → USB-UART → LoRa RF → remote Nano → LoRa RF → laptop loop. Demonstrate bidirectional RF commands, startup announcement, negative-command behavior, and 100 consecutive correct responses.

## Actual bench topology (operator reported)

| Endpoint | Equipment / connection |
| --- | --- |
| Ground | Windows PC, CP2102 USB-to-UART cable (HIJHYUL listing), COM4, one EBYTE E32-900T20D radio with antenna |
| Remote | Arduino Nano, SoftwareSerial D2 RX and D3 TX, breadboard, second EBYTE E32-900T20D radio with antenna |
| Logic | Nano D3 5 V to radio RXD via user-built resistor divider, measured 5 V input / ~3.3 V output; remote radio TXD to Nano D2 |
| Power | Remote breadboard regulated 5 V; ground adapter's factory-labeled 5 V supply wire reported in use |
| Mode | M0 and M1 intended tied LOW for normal mode; exact pin-level capture not archived |
| UART | 9600 baud on COM4 and remote SoftwareSerial |
| Protocol | `PING\n` → `PONG\n`; unknown command → `ERR\n`; startup `FIELDLINK READY` sent wirelessly using `lora.println` |
| Radio configuration | Actual RF channel/frequency, air rate, power, addressing, firmware version and antenna separation not recorded; hardware appeared interoperable in the successful bench test |
| Firmware | [tst002_lora.ino](tst002_lora.ino) — **exact source supplied by the operator** as `UART_LoRa_tst.ino` (renamed for repository convention). The actual source uses `char command[32]`, supporting 31 command bytes plus the null terminator. |
| Host test script | [test_lora_100.py](test_lora_100.py) — **exact executed source supplied by the operator** as `test_LoRa_100.py` (renamed for repository convention). |
| Raw data | [original user-uploaded CSV](tst002_results.csv) (100 rows) |

## Recorded automated results

The user-uploaded CSV has 100 numbered trials, each with response `PONG` and `Pass=True`. No missed responses or recorded timeouts in this run.

| Metric | Value |
| --- | ---: |
| Commands / trials | 100 |
| Pass | 100 |
| Fail | 0 |
| Observed success | 100% |
| Mean end-to-end round trip | 482.487 ms |
| Median end-to-end round trip | 482.226 ms |
| Minimum | 481.074 ms |
| Maximum | 493.071 ms |
| Sample standard deviation | 1.466 ms |

These times measure the host-observed complete command/response process, not RF propagation delay or MCU execution time. They include USB/serial interfaces, radio buffering and UART transport, and scheduling. A successful 100-trial bench run does not imply guaranteed delivery under other distances, interference, configurations or loads.

### Manual operator-reported tests

| Check | Observation | Assessment |
| --- | --- | --- |
| Initial RF command | `PING` returned `PONG` on COM4 | PASS (manual) |
| Wireless startup | User changed remote `setup()` to `lora.println("FIELDLINK READY")`; reset yielded expected message on COM4 | PASS (manual) |
| Invalid commands | Operator confirmed rejection | PASS (manual; transcript not archived) |
| Remote reset/reconnect | Operator confirmed successful recovery | PASS (manual; method/timing not archived) |
| Partial command and recovery | `PING` without newline: silence; next `PING\n`: `ERR`; next `PING\n`: `PONG` | **PASS (operator-reported manual check; no raw transcript)** |
| RF channel / TX power / antenna separation | Not captured | NOT CHARACTERIZED |
| Range / loss under interference | Not tested | NOT TESTED |

### Supplemental manual partial-command / recovery test (2026-12-16)

Performed by the operator using the **TST-002 LoRa hardware**, not the original TST-001 wired configuration.

| Step | Sent from ground station | Observed | Meaning |
| --- | --- | --- | --- |
| 1 | `PING` **without newline** | No response | Incomplete message buffered; parser waits for delimiter. |
| 2 | `PING\n` | `ERR` | Input concatenated as `PINGPING`, an invalid command; newline clears parser state. |
| 3 | `PING\n` | `PONG` | Parser recovered and accepted the next complete valid command. |

**PASS (manual operator report).** This confirms no premature dispatch, buffered partial input, invalid-command rejection, and next-command recovery on the wireless setup. No timestamped raw capture was supplied. The parser does **not** implement an incomplete-command timeout. This is TST-002 evidence and does not retroactively verify TST-001's wired test.

## Engineering interpretation and cautions

- The successful LoRa exchange provides end-to-end evidence of **bidirectional command/response over the tested RF link**.
- It supports `SYS-001` at the basic communication-proof level; `SYS-001` also mentions **telemetry**, so the full requirement remains **partially verified** pending application telemetry testing.
- The CSV tests command text after Python `strip()`; exact newline bytes are not independently proven by the recorded CSV.
- The test harness has no request IDs. Delayed responses could be attributed to the wrong request in adverse conditions; this run recorded no failures.
- Separate USB-debug and radio-serial paths mean seeing `FIELDLINK READY` over LoRa only after the user's firmware change was expected.
- RF operation should stay within appropriate regional frequency/power requirements, with antenna attached. Verification of exact settings and module power specifications remains an open hardware record.

## Verification assessment

**TST-002 baseline PASS for observed 100/100 bidirectional command/response tests.** This confirms the implemented bench demonstration; it does not close SYS-001 telemetry, radio range, long-duration reliability, message integrity, or physical deployment requirements.

## Evidence gaps / next actions

- [x] Archive exact operator-supplied `.ino` and executed Python script under stable repository names (original uploaded names recorded above).
- [ ] Capture the compile settings, board identifier and binary/firmware commit correspondence if independent reproducibility is required.
- [ ] Record RF frequency/channel, air data rate, radio power, module configuration, range/separation, supply measurements and full wiring photo/schematic.
- [ ] Save manual invalid-command and reset/reconnect terminal transcripts.
- [x] Partial-command-without-newline and subsequent valid-command recovery checked manually on TST-002 (sequence above).
- [ ] Future experiments: packet integrity, timeouts, sequence numbers, extended-duration and stressed-radio tests.

## Comparison to wired baseline

TST-001 had mean host-observed round trip ~12.56 ms; TST-002 measured 482.49 ms. The wireless setup is ~38.4× slower in this configuration; causes cannot be isolated from these measurements alone.
