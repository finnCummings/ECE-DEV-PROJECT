# TST-005 — Communication Protocol Efficiency & Message Integrity

**Project:** FIELDLINK  
**Status:** IN PROGRESS — sequenced heartbeat implementation and initial operator-reported bench checks PASS; full verification pending  
**Decision:** 2026-12-16 — owner rejected five-second-only polling due to delayed silent-failure detection. Subsequently approved refined test objective: **protocol efficiency, message correlation and stale-response rejection**, retaining TST-004's already-verified continuous link monitoring as baseline.  
**Baseline:** [TST-004](../TST-004_monitoring/test_report.md), continuous polling, link-loss/recovery observations, and canonical `FIELDLINK READY` startup announcement.

## Goal and rationale

TST-004 already demonstrated continuous monitoring, NO SIGNAL detection, READY/STANDBY recognition, and recovery. TST-005 will **not** retest those as its primary novelty. It adds sequence-correlated exchanges, protection against stale responses, and event-driven state reporting. TST-004 only suppressed repeated console output; it did not reduce LoRa request/response frequency. The earlier five-second-only liveness proposal was rejected because it delayed silent-failure detection.

**Keep continuous liveness supervision** through short, correlated heartbeat exchanges; **report state changes as events** rather than repeatedly sending full state text. Keep state reconciliation to recover from missed events. Test whether message payload bytes and/or measured airtime actually improve; one heartbeat request and one ACK at the same rate may not reduce transmission count. Efficiency changes must not eliminate link-loss detection. Sequence IDs establish *freshness/correlation*, not cryptographic integrity or bit-error detection; a separate checksum/CRC would be required to claim that level of message integrity.

## Protocol message format (heartbeat implemented; state events pending)

| Source | Message | Purpose |
| --- | --- | --- |
| Ground | `HB,<seq>\n` | Heartbeat request; sequence ID for matching |
| Remote | `ACK,<seq>\n` | Heartbeat response that matches the current request |
| Remote | `STATE,READY\n` | Operating state transitioned to READY |
| Remote | `STATE,STANDBY\n` | Operating state transitioned to STANDBY |
| Remote | `FIELDLINK READY\n` | Canonical startup event; not a health test |
| Ground | `STATUS\n` | Occasional state reconciliation when needed |
| Remote | `READY\n` / `STANDBY\n` | Current state snapshot for reconciliation |
| Ground local display | `NO SIGNAL` | Current heartbeat could not be confirmed before deadline |

TST-003/TST-004 do not implement sequenced heartbeats or unsolicited state events. The new TST-005 reference Nano firmware and Python monitor now implement the heartbeat protocol, with operator-confirmed manual bench results; unsolicited STATE events are not yet implemented. See [session report](test_report.md), [Nano reference sketch](tst005_remote.ino), and [Python reference monitor](tst005_heartbeat.py).

## Initial timing targets for bench characterization

- Heartbeat start interval: **1 second** (design target, not measured or guaranteed).
- Heartbeat response timeout: **2 seconds** after a specific request, allowing observed earlier LoRa latency.
- Because sending one request per second with a 2-second timeout permits overlap, implement **at most one outstanding heartbeat at a time**, or another explicit correlation/state machine, and define scheduling accordingly.
- The implemented sequential Python monitor has one outstanding request. Its two-consecutive-miss threshold and 2 s timeout mean a failed connection can take multiple seconds to report NO SIGNAL, and the cadence slows under timeouts. Actual latency was not measured.
- Choose a reasonable periodic state reconciliation interval **after measuring** link behavior and event reliability; it must correct missed STATE events within a documented bound.

## Acceptance criteria — new capabilities (partially executed)

1. Implement and archive new Nano firmware with `HB,<seq>` parsing, matched `ACK,<seq>` replies, `FIELDLINK READY` boot event, and one `STATE,...` event per genuine READY/STANDBY transition.
2. Implement Python asynchronous/event-aware receive logic that can distinguish heartbeat replies, unsolicited STATE messages, startup events and errors.
3. Verify matched sequence IDs and reject stale/mismatched heartbeat replies; distinguish this freshness check from actual content integrity verification.
4. Verify READY → STANDBY → READY under continuous heartbeats; observe state updates without duplicate console messages.
5. Deliberately power off the remote, measure detection delay, and verify that NO SIGNAL appears even though no shutdown event can be transmitted.
6. Restore power, verify remote-start event and heartbeat recovery, and reconcile actual state.
7. Demonstrate recovery from a deliberately missed state-change event via periodic reconciliation.
8. Count transmitted/received heartbeat and state-event messages, and compare payload bytes against equivalent-duration TST-004 runs. Only claim RF-airtime savings if measured or justified from actual configuration; do not infer them from fewer console lines.
9. Preserve raw timestamps, logs, code version, wiring/RF settings, serial port, timeout policy and termination behavior.
10. If message corruption detection is in scope, specify and independently verify a checksum/CRC method in a later test phase; sequence correlation alone does not meet COM-003.

## Boundaries

- Heartbeats confirm **communications responsiveness**, not complete CPU, motor, sensor or electrical health.
- `NO SIGNAL` is a **ground inference** after a missed expected response, never an event the powered-off remote can transmit.
- Event messages are not yet guaranteed to arrive; delivery assurance or reconciliation is necessary to avoid stale states.
- A remote-controlled vehicle also requires a **local motion failsafe**, independent of any ground-station diagnostic status.
- TST-005 heartbeat implementation was exercised manually on 2026-12-16: 8/8 Nano command checks, initial Python connection, two misses -> NO SIGNAL, power restoration recovery, and sequence rollover all operator-reported PASS. Full test remains open, with stale ACK injection, STATE events/reconciliation and comparative traffic measurements pending. No RF efficiency or data corruption detection claim is made. TST-004 remains CLOSED.
