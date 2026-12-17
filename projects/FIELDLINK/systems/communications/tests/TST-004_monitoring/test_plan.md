# TST-004 — Executed Functional Test Plan

**Date:** 2026-12-16  
**Disposition:** CLOSED — manual PASS. See [test report](test_report.md).

## Intent

Demonstrate continual STATUS polling from the laptop, READY/STANDBY/no-response interpretation, automatic detection of post-power-cycle recovery, and change-only display of recognized state. Validate canonical startup message `FIELDLINK READY` as an independent event.

## Procedure and recorded result

1. Power remote and start initial [Python monitor](test_monitor.py). **PASS:** repeated READY responses.
2. Disconnect remote power while monitor runs. **PASS:** NO SIGNAL reported on multiple checks.
3. Restore remote power without restarting Python. **PASS:** READY responses resumed.
4. Place remote in software STANDBY and run monitor. **PASS:** repeated STANDBY shown in separate trial.
5. Use [updated monitor](test_002_monitor.py) with change-only reporting; deliberately power-cycle remote with standardized firmware startup announcement. **PASS:** state changes reported, two startup events recognized separately, no unexpected ERROR in final screenshot.
6. Terminate monitor with Ctrl+C. **PASS:** program stopped and serial port close code present in uploaded scripts.

**Acceptance scope:** all manual functional checks observed; no RF airtime reduction, quantified reliability claim, independent binary capture of final Arduino firmware, or end-to-end request-response correlation is implied.
