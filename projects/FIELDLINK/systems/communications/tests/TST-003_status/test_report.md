# TST-003 — Wireless Remote Status Monitoring Test Report

**Project:** FIELDLINK  
**Test:** TST-003  
**Date:** 2026-12-16 (operator reported)  
**Disposition:** **Manual functional verification PASS; initial milestone wrapped up.**  
**Baseline:** [TST-002 bidirectional LoRa](../TST-002_lora/test_report.md)  
**Evidence type:** Operator observations in the development conversation; no TST-003 automated trial CSV or terminal capture archived.

## Objective

Add meaningful state-dependent command behavior to the existing two-radio FIELDLINK system, and implement a simple Python ground-side status query which distinguishes a communicating READY or STANDBY device from a missing response.

This TST-003 is **remote status monitoring**, not the earlier abandoned time-synchronization idea. READY and STANDBY are **simulated firmware states**, not comprehensive measurements of physical device health.

## As-tested hardware and software

- Ground: Windows computer, CP2102 USB-UART adapter on COM4, EBYTE E32-900T20D LoRa radio and antenna.
- Remote: Arduino Nano with EBYTE E32-900T20D radio and antenna; SoftwareSerial RX on D2 and TX on D3 with previously measured 5 V-to-~3.3 V divider on the Nano transmit line.
- UART rate: 9600 baud; newline-terminated ASCII commands.
- Firmware: [`sysStatus_test.ino`](sysStatus_test.ino) — exact uploaded operator-supplied TST-003 Nano source, preserved under its original filename.
- Host software: [`test_status.py`](test_status.py) — exact uploaded operator-supplied Python source, preserved under its original filename. The script makes **one** request, not continuous status polling.
- Existing TST-001 and TST-002 records/firmware are retained unchanged as earlier baselines.
- Exact radio RF configuration, node separation, Nano compile options, and binary are not recorded in this test.

## Actual command behavior

| Command | Firmware state | Expected remote reply |
| --- | --- | --- |
| `PING\n` | READY | `PONG\n` |
| `PING\n` | STANDBY | `PING\n` (echo) |
| `STATUS\n` | READY | `READY\n` |
| `STATUS\n` | STANDBY | `STANDBY\n` |
| `SET,STANDBY\n` | Either | `ACK\n`, set `systemReady = false` |
| `SET,READY\n` | Either | `ACK\n`, set `systemReady = true` |
| Other completed command | Either | `ERR\n` |
| `STATUS\n` with no response before timeout | Communication unconfirmed | Ground Python displays `STATUS: NO SIGNAL` (not a Nano message) |

The firmware starts with `bool systemReady = true` and sends `FIELDLINK TST-003 READY` at startup. State is reset to READY on reboot and is not retained in nonvolatile storage.

## Operator-reported functional verification (2026-12-16)

| Test observation | Result |
| --- | --- |
| Wireless startup announcement appeared on the ground station | **PASS — manual** |
| READY-state `PING` returns `PONG` | **PASS — manual** |
| `STATUS` returns `READY` in READY | **PASS — manual** |
| `SET,STANDBY` acknowledged; `STATUS` then returned `STANDBY` | **PASS — manual** |
| In STANDBY, `PING` echoes `PING`, rather than `PONG` | **PASS — manual** |
| `SET,READY` acknowledged; READY behavior restored | **PASS — manual** |
| Invalid commands were rejected (`ERR`) | **PASS — manual** |
| With remote Nano and radio powered off, one-shot host status query displayed `NO SIGNAL` | **PASS — manual** |
| READY, STANDBY, and NO SIGNAL one-shot Python checks | **PASS — operator confirmed no issues** |

The above outcomes were reported by the operator. They are **not** a 100/100 automated TST-003 campaign. Earlier 100/100 LoRa results belong to **TST-002 only**.

## Host program details and diagnostic limitations

The Python test opens COM4 at 9600 baud with `timeout=2`, clears the input buffer, transmits `STATUS\n`, calls `readline()`, and displays READY, STANDBY, NO SIGNAL (empty response), or ERROR (other nonempty response). It then closes COM4.

`NO SIGNAL` means **no complete line was received within the two-second serial read timeout**. It does **not** prove the remote is physically powered off: RF interference, disconnected antenna, bad supply, reset, cable faults and incomplete line termination may appear similar.

The script currently has no retries, sequence IDs, periodic polling, persistent telemetry logging, or heartbeat tracking. Unexpected and malformed responses are not counted as NO SIGNAL unless empty after decoding and stripping; a partially received non-newline reply may be classified as ERROR. `reset_input_buffer()` reduces stale input but does not guarantee freshness under all delayed-response conditions.

The remote firmware uses a 32-byte command buffer (31 payload characters + NUL), newline-gated parsing, and discard-until-newline on oversized commands. These mechanisms were inherited from the TST-002 baseline; they were not separately stress-tested as part of TST-003.

## Verification scope and next work

**Completed:** a communicating remote node can be deliberately switched between READY and STANDBY; state changes affect both STATUS and PING replies, and a one-shot Python interface can report a missing response as NO SIGNAL.

**Not established:** physical device health, measured uptime, automatic recovery after RF loss, guaranteed packet delivery, packet sequence/freshness, repeatability statistics for TST-003, long-duration reliability or range, or fully verified diagnostic rules.

**Disposition:** preserve this successful manual software milestone. Future work can introduce periodic polling, structured diagnostic events, command-response correlation, and actual hardware-health criteria through separately scoped work. TST-001 remains closed; no re-test of TST-001 is required.
