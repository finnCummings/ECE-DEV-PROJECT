# FIELDLINK Startup Announcement Convention

**Established:** 2026-12-16, during TST-004  
**Standard line transmitted by remote at initialization:** `FIELDLINK READY\n`

- `FIELDLINK READY` = **startup event**, indicating the firmware reached its startup-announcement statement.
- `READY` = **reported operating state** (simulated software state in current tests).
- `STANDBY` = remote powered and responding, intentionally in inactive software state.
- `NO SIGNAL` = **ground-side diagnosis**, not a message transmitted by the remote; means no complete expected response before timeout.

The startup announcement deliberately has no test identifier. Future FIELDLINK firmware should transmit `FIELDLINK READY` consistently, while diagnostic or debug interfaces may separately record firmware/test identity.

The original historical TST-001 to TST-003 sources are unchanged. TST-004 operator reported reflashing a TST-003-derived sketch with this startup string, but **the exact final reflashed Nano source was not uploaded for TST-004**. The approved change is therefore documented as the following minimum firmware substitution:

```cpp
// Replace the historical TST-003 startup announcement:
lora.println("FIELDLINK TST-003 READY");
Serial.println("FIELDLINK TST-003 READY");

// With the new standardized startup announcement:
lora.println("FIELDLINK READY");
Serial.println("FIELDLINK READY");
```

TST-004's archived [test_002_monitor.py](test_002_monitor.py) recognizes the standardized message as an event. Its simplistic `readline()` strategy **may still consume an unsolicited boot announcement in place of the response to the current STATUS poll**; message correlation and event/response separation remain future work. The `continue` branch also skips the normal one-second sleep for that loop iteration.
