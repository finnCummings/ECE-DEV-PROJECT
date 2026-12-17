# TST-005 — Continuous Heartbeat + Event-Driven Status Updates

**Project:** FIELDLINK  
**Status:** DESIGN BASELINE AGREED — implementation and testing pending  
**Decision:** 2026-12-16 — owner rejected five-second-only status polling because silent remote failures would remain undetected too long. Adopt heartbeat + status-update architecture.  
**Baseline:** [TST-004](../TST-004_monitoring/test_report.md), continuous polling, link-loss/recovery observations, and canonical `FIELDLINK READY` startup announcement.

## Goal and reasoning

TST-004 only suppressed repeated console output; it did not reduce LoRa request/response frequency. The prior TST-005 proposal of five-second liveness checks was rejected as providing too little supervision of unexpected power loss or firmware malfunction.

**Keep continuous liveness supervision** through short, correlated heartbeat exchanges; **report state changes as events** rather than continually sending a full status message. Keep periodic state reconciliation to recover from missed events. Event traffic optimization must never eliminate link-loss detection.

## Candidate message format (not implemented)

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

The current TST-003/TST-004 remote firmware does **not** implement the proposed heartbeat sequence format or unsolicited state events. New code must live in separate TST-005 files.

## Initial timing targets for bench characterization

- Heartbeat start interval: **1 second** (design target, not measured or guaranteed).
- Heartbeat response timeout: **2 seconds** after a specific request, allowing observed earlier LoRa latency.
- Because sending one request per second with a 2-second timeout permits overlap, implement **at most one outstanding heartbeat at a time**, or another explicit correlation/state machine, and define scheduling accordingly.
- For a sequential one-outstanding-request implementation, the maximum idealized power-loss reporting delay is on the order of **heartbeat period + response timeout (around 3 s)**, excluding host/RF delay and scheduling; actual latency must be measured.
- Choose a reasonable periodic state reconciliation interval **after measuring** link behavior and event reliability; it must correct missed STATE events within a documented bound.

## Verification (not yet executed)

1. Implement and archive new Nano firmware with `HB,<seq>` parsing, matched `ACK,<seq>` replies, `FIELDLINK READY` boot event, and one `STATE,...` event per genuine READY/STANDBY transition.
2. Implement Python asynchronous/event-aware receive logic that can distinguish heartbeat replies, unsolicited STATE messages, startup events and errors.
3. Verify matched sequence IDs and reject stale/mismatched heartbeat replies.
4. Verify READY → STANDBY → READY under continuous heartbeats; observe state updates without duplicate console messages.
5. Deliberately power off the remote, measure detection delay, and verify that NO SIGNAL appears even though no shutdown event can be transmitted.
6. Restore power, verify remote-start event and heartbeat recovery, and reconcile actual state.
7. Demonstrate recovery from a deliberately missed state-change event via periodic reconciliation.
8. Count transmitted/received heartbeat and state-event messages; compare under equivalent conditions to a TST-004 run. Distinguish bytes/message counts from actual RF airtime and refrain from claiming savings without evidence.
9. Preserve raw timestamps, logs, code version, wiring/RF settings, serial port, timeout policy and termination behavior.

## Boundaries

- Heartbeats confirm **communications responsiveness**, not complete CPU, motor, sensor or electrical health.
- `NO SIGNAL` is a **ground inference** after a missed expected response, never an event the powered-off remote can transmit.
- Event messages are not yet guaranteed to arrive; delivery assurance or reconciliation is necessary to avoid stale states.
- A remote-controlled vehicle also requires a **local motion failsafe**, independent of any ground-station diagnostic status.
- No TST-005 implementation has run yet, and no new performance claim is made. TST-004 remains CLOSED.
