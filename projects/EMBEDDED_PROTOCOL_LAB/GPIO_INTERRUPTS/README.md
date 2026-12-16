# GPIO / INTERRUPTS — Learning Track

**Project:** [Embedded Protocol Lab](../)  
**Status:** Draft curriculum — awaiting project requirements approval  
**Module ID convention:** MOD_001 restarts inside each protocol; cite as GPIO_INTERRUPTS-MOD-001 across projects.

## Why this track exists
Study signal/protocol theory, register/datapath mechanics, code interpretation, and hardware/software tradeoffs. **FIELDLINK is the practical lab**, with real firmware and hardware verification tracked there.

## Module sequence

| Module | Topic | Theory outcome |
| --- | --- | --- |
| [MOD_001](MOD_001/) | GPIO Registers and Digital Electrical Behavior | Configure a pin using DDRx/PORTx/PINx and read an input; compare with digitalWrite/digitalRead. |
| [MOD_002](MOD_002/) | Polling, Debounce and State Machines | Implement software debounce and an edge-counting state machine. |
| [MOD_003](MOD_003/) | External and Pin-Change Interrupts | Switch from polling to interrupt event count using ISR-safe shared data handling. |

Each module follows the [academic module template](../module_template.md). **All modules are proposed theory lessons, not yet marked complete.** Device-specific register details must be checked against the exact hardware datasheet and revision.
