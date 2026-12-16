# TIMERS / PWM — Learning Track

**Project:** [Embedded Protocol Lab](../)  
**Status:** Draft curriculum — awaiting project requirements approval  
**Module ID convention:** MOD_001 restarts inside each protocol; cite as TIMERS_PWM-MOD-001 across projects.

## Why this track exists
Study the physical communication/control behavior, register/data path, low-level implementation, measurement and engineering tradeoffs. Labs use verified existing hardware where appropriate; [FIELDLINK](../../FIELDLINK/) results are references, **not** EPL lab completions.

## Module sequence

| Module | Topic | Target demonstration |
| --- | --- | --- |
| [MOD_001](MOD_001/) | Hardware Counters, Prescalers and Compare Matches | Predict a timer interval; configure a timer to trigger a periodic event without delay(). |
| [MOD_002](MOD_002/) | PWM Generation, Frequency and Duty Cycle | Generate multiple PWM duty cycles and predict signal timing. |
| [MOD_003](MOD_003/) | Input Capture and Precision Timing | Capture pulse width or frequency using appropriate timer capability and compare against a known reference. |

Each module follows the [academic module template](../module_template.md). **All modules currently planned, not yet tested.** Device-specific register details must be checked against the exact hardware datasheet and revision.
