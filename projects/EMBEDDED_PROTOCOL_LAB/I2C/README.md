# I2C — Learning Track

**Project:** [Embedded Protocol Lab](../)  
**Status:** Draft curriculum — awaiting project requirements approval  
**Module ID convention:** MOD_001 restarts inside each protocol; cite as I2C-MOD-001 across projects.

## Why this track exists
Study the physical communication/control behavior, register/data path, low-level implementation, measurement and engineering tradeoffs. Labs use verified existing hardware where appropriate; [FIELDLINK](../../FIELDLINK/) results are references, **not** EPL lab completions.

## Module sequence

| Module | Topic | Target demonstration |
| --- | --- | --- |
| [MOD_001](MOD_001/) | I²C Bus, Pull-Ups and Addressed Transactions | Draw START → address/RW → ACK → data → ACK/NACK → STOP; identify rise time and bus idle state. |
| [MOD_002](MOD_002/) | TWI Registers, State Codes and Memory Flow | Map START, address, write/read and STOP into TWI control/data register actions; track received byte into SRAM. |
| [MOD_003](MOD_003/) | Register-Level I²C Device Read and Fault Handling | Read a documented peripheral ID or measurement register; implement bounded timeout and error return. |

Each module follows the [academic module template](../module_template.md). **All modules currently planned, not yet tested.** Device-specific register details must be checked against the exact hardware datasheet and revision.
