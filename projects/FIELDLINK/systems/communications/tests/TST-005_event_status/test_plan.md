# TST-005 — Event-Driven Status + Low-Rate Liveness Polling

**Project:** FIELDLINK  
**Status:** **PLANNED — no code executed or results claimed**  
**Scope established:** 2026-12-16  
**Baseline:** [TST-004](../TST-004_monitoring/test_report.md) continuous polling and startup-event recognition.

## Problem

TST-004 only suppressed duplicate **console output**. Every completed polling cycle still transmits `STATUS\n` and normally receives a remote reply, even when the state has not changed. This consumes LoRa airtime. Operator objective: **monitor the link and operating state, but minimize redundant RF status traffic while preserving NO SIGNAL detection and state-change reporting**.

## Proposed approach (design proposal, not verified)

- Remote Nano sends a state-change event immediately on transitions to READY or STANDBY, and the standardized `FIELDLINK READY` startup event after initialization.
- Ground station maintains a last-known state and prints changes only.
- Keep a **low-rate liveness check** from ground because a powered-off remote cannot report its own loss. For an initial learning prototype, propose `STATUS\n` every **5 s** rather than after every 1 s cycle; use a **2 s response timeout** once queried. Final timeout/interval values require test confirmation and should be exposed as constants.
- If a liveness query times out, display NO SIGNAL; when the next valid response arrives, display recovery. Do **not** claim instantaneous detection. In the worst case it takes roughly one poll interval + serial timeout to recognize loss, excluding radio/host variation.
- Treat startup announcements and status changes as separate event classes. In the longer term, use sequence IDs and ACK/retries for events; otherwise a lost RF event may leave the displayed state stale until a successful poll.

## Candidate wire messages

| Source | Message | Meaning |
| --- | --- | --- |
| Remote | `FIELDLINK READY\n` | Startup event, not an operating-state diagnosis |
| Remote | `STATE,READY\n` | Proposed unsolicited READY transition event |
| Remote | `STATE,STANDBY\n` | Proposed unsolicited STANDBY transition event |
| Ground | `STATUS\n` | Low-rate liveness/status request |
| Remote | `READY\n` or `STANDBY\n` | Reply to STATUS |
| Ground | NO SIGNAL (local UI only) | No expected reply before timeout |

`STATE,...` is **proposed for TST-005** and is not supported by the TST-003 or two-wheel robot historical source.

## Initial verification and evidence to collect

1. Baseline: capture elapsed test duration, ground request count, remote response count, and operator-visible status changes from TST-004 behavior; avoid inventing counters from screenshots.
2. Implement TST-005 event messages in a **new** Nano firmware file, leaving historical firmware files untouched.
3. Implement a ground receiver that can accept unsolicited events between poll requests and correlate/handle status replies without mistaking a boot event for a response.
4. Verify READY→STANDBY→READY as the ground program remains running.
5. Power off the Nano: show eventual NO SIGNAL despite no shutdown packet.
6. Restore power: show startup event and restored READY without restarting ground code.
7. Measure status request/response/event message counts and elapsed test duration and compare RF message traffic against equal-length TST-004 baseline conditions; distinguish **message counts** from actual measured on-air time.
8. Verify Ctrl+C releases COM4, unexpected messages do not become false states, and no unverified test passes are claimed.

## Important limits

The initial design is not safety-critical and cannot guarantee event delivery. A missed `STATE,...` event may be corrected only by periodic polling. No RF-airtime or power savings have been established. Proposed event messages and polling behavior require actual software development and test before TST-005 can be marked PASS.

**First implementation step:** create a small Nano function that emits `STATE,READY` and `STATE,STANDBY` only when `systemReady` actually changes, then keep periodic ground polling as a separate responsibility. Preserve historical TST-004 results and the `FIELDLINK READY` convention.
