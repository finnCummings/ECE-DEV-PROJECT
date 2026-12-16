# TST-003 — Remote Status Monitoring: Test Plan and Disposition

**Project:** FIELDLINK  
**Test ID:** TST-003  
**Date:** 2026-12-16  
**Disposition:** Initial one-shot status-monitoring milestone executed; **manual functional checks PASS**.

## Purpose

Extend TST-002 PING/PONG over LoRa into a simple software-driven state machine. No new sensors or custom hardware required. Keep the Python ground interface minimal and emphasize C++ logic on the remote Nano.

## Configuration and inputs

- Remote: [exact uploaded Nano firmware](sysStatus_test.ino), SoftwareSerial D2/D3, 9600 baud; remote LoRa radio plus antenna.
- Ground: PC with COM4 CP2102 USB-UART and matching LoRa radio; [exact uploaded one-shot host script](test_status.py).
- Messages are newline-terminated ASCII strings. `READY` and `STANDBY` are simulated firmware states.
- Python ground detection uses one `STATUS\n` command and a 2-second `readline()` timeout.

## Verification matrix

| Step | Action | Expected | As reported |
| --- | --- | --- | --- |
| 1 | Start/reboot Nano | `FIELDLINK TST-003 READY` over LoRa | PASS — manual |
| 2 | `PING` in initial READY state | `PONG` | PASS — manual |
| 3 | `STATUS` in READY | `READY` | PASS — manual |
| 4 | `SET,STANDBY` | `ACK`; state becomes STANDBY | PASS — manual |
| 5 | `STATUS` in STANDBY | `STANDBY` | PASS — manual |
| 6 | `PING` in STANDBY | Echo `PING` | PASS — manual |
| 7 | `SET,READY` | `ACK`; state becomes READY | PASS — manual |
| 8 | `STATUS` / `PING` after returning to READY | `READY` / `PONG` | PASS — manual |
| 9 | Unknown command | `ERR` | PASS — manual |
| 10 | Run one-shot Python STATUS with remote operating in READY | `STATUS: READY` | PASS — operator reported |
| 11 | Run one-shot Python STATUS with remote operating in STANDBY | `STATUS: STANDBY` | PASS — operator reported |
| 12 | Fully power down remote Nano and radio; run Python status | `STATUS: NO SIGNAL` after timeout | PASS — operator reported |

## Evidence and limitations

See [test report](test_report.md). Manual outcomes were reported in conversation; raw TST-003 run logs and an automated 100-message dataset do not exist. Do not confuse this with the 100/100 measurements in TST-002.

`NO SIGNAL` is a ground-side timeout conclusion, not a response from an unpowered radio. `READY` and `STANDBY` are software-controlled demonstrations, not actual component-health diagnostics.

**End of session:** TST-003 baseline software behavior demonstrated; no further work scheduled or test run implied. Future improvements belong to subsequent work, and TST-001 remains closed.
