# FIELDLINK Startup Announcement Convention

**Established:** 2026-12-16, during TST-004  
**Standard line transmitted by remote at initialization:** `FIELDLINK READY\n`

- `FIELDLINK READY` = **startup event**, indicating the firmware reached its startup-announcement statement.
- `READY` = **reported operating state** (simulated software state in current tests).
- `STANDBY` = remote powered and responding, intentionally in inactive software state.
- `NO SIGNAL` = **ground-side diagnosis**, not a message transmitted by the remote; means no complete expected response before timeout.

The startup announcement deliberately has no test identifier. Future FIELDLINK firmware should transmit `FIELDLINK READY` consistently, while diagnostic or debug interfaces may separately record firmware/test identity.

The original historical TST-001 to TST-003 sources are unchanged. The operator confirmed TST-004 Nano code was otherwise the exact TST-003 source, with the startup text changed to `FIELDLINK READY`. The corresponding reproducible source variant is archived as [tst004_remote.ino](tst004_remote.ino), constructed by making only those two substitutions to the archived TST-003 sketch. It is an operator-confirmed reconstruction, not an independently extracted compiled binary or a separately uploaded exact source file. The substitution is:

```cpp
// Replace the historical TST-003 startup announcement:
lora.println("FIELDLINK TST-003 READY");
Serial.println("FIELDLINK TST-003 READY");

// With the new standardized startup announcement:
lora.println("FIELDLINK READY");
Serial.println("FIELDLINK READY");
```

TST-004's archived [test_002_monitor.py](test_002_monitor.py) recognizes the standardized message as an event. Its simplistic `readline()` strategy **may still consume an unsolicited boot announcement in place of the response to the current STATUS poll**; message correlation and event/response separation remain future work. The `continue` branch also skips the normal one-second sleep for that loop iteration.
