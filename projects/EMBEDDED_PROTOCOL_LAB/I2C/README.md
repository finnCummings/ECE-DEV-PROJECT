# I2C — Learning Track

**Project:** [Embedded Protocol Lab](../)  
**Status:** Draft curriculum — awaiting project requirements approval  
**Module ID convention:** MOD_001 restarts inside each protocol; cite as I2C-MOD-001 across projects.

## Why this track exists
Study signal/protocol theory, register/datapath mechanics, code interpretation, and hardware/software tradeoffs. **FIELDLINK is the practical lab**, with real firmware and hardware verification tracked there.

## Module sequence

| Module | Topic | Theory outcome |
| --- | --- | --- |
| [MOD_001](MOD_001/) | I²C Bus, Pull-Ups and Addressed Transactions | Draw START → address/RW → ACK → data → ACK/NACK → STOP; identify rise time and bus idle state. |
| [MOD_002](MOD_002/) | TWI Registers, State Codes and Memory Flow | Map START, address, write/read and STOP into TWI control/data register actions; track received byte into SRAM. |
| [MOD_003](MOD_003/) | Register-Level I²C Device Read and Fault Handling | Trace the register-level read sequence and explain NACK, timeout and bus-stuck errors. |

Each module follows the [academic module template](../module_template.md). **All modules are proposed theory lessons, not yet marked complete.** Device-specific register details must be checked against the exact hardware datasheet and revision.
