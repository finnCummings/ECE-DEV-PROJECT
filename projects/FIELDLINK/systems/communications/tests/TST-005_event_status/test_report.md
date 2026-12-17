# TST-005 — Session report (2026-12-16)

**Disposition:** IN PROGRESS — sequenced heartbeat bench milestone PASS; full approved TST-005 acceptance criteria not yet met.  
**Evidence class:** operator-reported manual results in development conversation; no raw serial capture, timestamped dataset, exact flashed binary, or byte-exact executed Python file supplied.

## Configuration and files

- Arduino Nano remote, EBYTE UART-LoRa link via SoftwareSerial D2/D3 at 9600 baud, ground CP2102/COM4, line-delimited ASCII.
- `tst005_remote.ino`: reference source provided in session and reported uploaded. It is **not** independently confirmed byte-for-byte equivalent to the sketch flashed on the board.
- `tst005_heartbeat.py`: reference Python monitor provided in session; operator reported using the monitor, but did not upload the exact executed source.
- Heartbeat request `HB,<seq>` and reply `ACK,<seq>`, decimal sequence 0–255; ground increments modulo 256. Nano validates digits/range, preserves PING/STATUS/SET commands.
- Python: only the current matching ACK counts; 2 consecutive timed-out requests display NO SIGNAL; a matched ACK reconnects. Nominal heartbeat interval 1 s; timeout 2 s; under timeout, cadence slows, so detection is not necessarily 2 s.

## Operator-reported observed results

| Manual check | Outcome |
| --- | --- |
| `HB,0` → `ACK,0` | PASS |
| `HB,42` → `ACK,42` | PASS |
| `HB,255` → `ACK,255` | PASS |
| `HB,256` → `ERR` | PASS |
| `HB,ABC` → `ERR` | PASS |
| `HB,` → `ERR` | PASS |
| READY `PING` → `PONG` | PASS |
| READY `STATUS` → `READY` | PASS |
| Python initial HB/ACK → CONNECTED | PASS (operator observed) |
| Two consecutive missed heartbeats → NO SIGNAL | PASS (operator confirmed) |
| Remote power restoration → automatic CONNECTED without restarting Python | PASS (operator confirmed) |
| Automatic sequence rollover 255 → 0 | PASS (operator confirmed) |

These are manual functional observations, **not** a reproducible automated reliability or timing characterization. A successful reply does not certify full device health.

## Outstanding before full TST-005 closure

- Deliberately inject mismatched/delayed ACKs and verify ground rejects stale responses; sequence numbers alone cannot exclude same-ID late responses after wrap.
- Implement unsolicited `STATE,READY` / `STATE,STANDBY` on genuine transitions while continuous heartbeat monitoring continues, and parse these asynchronously at ground.
- Demonstrate status transition sequence and recovery from deliberately lost STATE event via periodic STATUS reconciliation.
- Compare actual message counts / payload-byte totals against equivalent-duration TST-004; never infer RF airtime reduction solely from printed output.
- Preserve raw time-stamped logs, serial/RF configuration and measured detection latency; determine checksum/CRC scope separately if payload corruption detection is required.

## Next session

**Start with stale ACK rejection:** intentionally generate a mismatched `ACK,<seq>` while a different `HB,<seq>` is outstanding and confirm it is logged as UNMATCHED and does not reset the miss counter. Then implement and test state-change events and reconciliation. Preserve TST-004 as CLOSED.
