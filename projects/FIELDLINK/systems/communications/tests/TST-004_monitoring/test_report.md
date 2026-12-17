# TST-004 — Continuous Status Monitoring and Link Recovery

**Project:** FIELDLINK  
**Date:** 2026-12-16 (operator demonstration)  
**Disposition:** **CLOSED — manual functional objectives PASS**  
**Tested transport:** bidirectional EBYTE UART-LoRa modules, ground CP2102 on COM4 at 9600 baud; Arduino Nano remote in the communications-only TST-003 wiring configuration. No motors were used during this test.

## Objective

Extend the one-shot TST-003 `STATUS` query into continuing ground-side monitoring and show: repeated READY replies, power-off detection, return to READY following power restoration, STANDBY detection, and reporting only on changes. Define a stable startup event distinct from operating status.

## Archived source and configuration

- [test_monitor.py](test_monitor.py) — **exact uploaded** first version: repeat `STATUS\n` with a 2 s `readline()` timeout and a 1 s sleep after each completed poll; display every result.
- [test_002_monitor.py](test_002_monitor.py) — **exact uploaded** final version: same polling behavior, with `previousStatus` to display state changes only, and special handling of `FIELDLINK READY` as `EVENT: REMOTE STARTUP`.
- Remote Nano: operator clarified the tested firmware was **the TST-003 source with only the startup announcement changed to `FIELDLINK READY`** (LoRa and USB debug prints). This operator-confirmed variant is archived as [tst004_remote.ino](tst004_remote.ino), reconstructed directly from the exact archived TST-003 source using those two string substitutions. It is not a separate byte-for-byte operator upload or captured compiled binary. Original TST-003 firmware remains unchanged; see [startup convention](startup_convention.md).
- Initial exploration used the separately archived two-wheel robot firmware even though motors were disconnected. Its `FIELDLINK CAR READY` boot message was reported as ERROR by the first monitor; this prompted switching to TST-003-based remote firmware and standardizing the announcement.

## Results supported by screenshots supplied in conversation

| Evidence / observation | Result |
| --- | --- |
| Original continuous polling displayed 10 consecutive READY entries | **PASS — observed manual** |
| Operator powered off remote; monitor displayed 3 consecutive NO SIGNAL entries | **PASS — observed manual** |
| Operator powered remote on; monitor resumed with 4 consecutive READY entries **without Python restart** | **PASS — observed manual** |
| Separate STANDBY run displayed 3 consecutive STANDBY entries | **PASS — observed manual** |
| Ctrl+C caused monitoring to end with `Monitoring stopped.` | **PASS — observed manual** |
| Final change-only script displayed READY, NO SIGNAL, READY transitions with duplicate identical state lines suppressed | **PASS — observed manual** |
| Final script displayed two `EVENT: REMOTE STARTUP` messages during intentional power cycling, followed by READY; no false ERROR in that run | **PASS — observed manual** |

Screenshots were provided in the development conversation and manually reviewed. Their **binary image files were not committed to this repository**, so this report is a transcribed summary of the observable output rather than a raw machine-readable event log or downloadable screenshot archive. No measured timestamps, repeatability dataset, packet-loss statistics, or latency distributions were collected for TST-004. A complete READY → STANDBY → READY switch within a single uninterrupted monitoring run was not shown; STANDBY recognition was verified separately.

## Example final observed change sequence (from operator screenshot)

```text
FIELDLINK TST-004
Monitoring remote node...
STATUS CHANGE: READY
STATUS CHANGE: NO SIGNAL
STATUS CHANGE: READY
STATUS CHANGE: NO SIGNAL
EVENT: REMOTE STARTUP
STATUS CHANGE: READY
STATUS CHANGE: NO SIGNAL
EVENT: REMOTE STARTUP
STATUS CHANGE: READY

Monitoring stopped.
```

## Interpretation and limitations

- This test demonstrates **monitoring without repeated operator output**, **not** a reduction in radio airtime: Python still transmits one `STATUS` request and generally receives a response on each polling cycle.
- `NO SIGNAL` means a read timed out. In these operator-controlled trials, power was deliberately removed; in ordinary operation the same symptom could have several causes.
- `FIELDLINK READY` is a startup event, not a health attestation.
- No request IDs, freshness checking, CRC, application-level loss accounting, retry/ACK policy, or durable logging. Buffer resets may discard unsolicited events; a delayed response can be misattributed. The startup-event `continue` path skips normal sleep.
- The operator confirmed the final Nano logic was otherwise exactly TST-003. [tst004_remote.ino](tst004_remote.ino) is a reproducible **operator-confirmed reconstruction** of that variant; it was not independently recovered from a binary or separately uploaded.

**Conclusion:** Initial TST-004 objectives met under operator-reported manual bench conditions. Preserve as a completed functional milestone and address **actual RF traffic minimization** in [TST-005](../TST-005_event_status/test_plan.md).
