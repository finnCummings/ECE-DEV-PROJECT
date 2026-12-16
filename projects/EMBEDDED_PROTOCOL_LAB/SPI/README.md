# SPI — Learning Track

**Project:** [Embedded Protocol Lab](../)  
**Status:** Draft curriculum — awaiting project requirements approval  
**Module ID convention:** MOD_001 restarts inside each protocol; cite as SPI-MOD-001 across projects.

## Why this track exists
Study the physical communication/control behavior, register/data path, low-level implementation, measurement and engineering tradeoffs. Labs use verified existing hardware where appropriate; [FIELDLINK](../../FIELDLINK/) results are references, **not** EPL lab completions.

## Module sequence

| Module | Topic | Target demonstration |
| --- | --- | --- |
| [MOD_001](MOD_001/) | SPI Electrical Interface and Clocked Shifting | Draw a bit transaction for one SPI mode; run a known-good library transaction and inspect the four signals. |
| [MOD_002](MOD_002/) | SPI Peripheral Registers and Data Path | Trace two simultaneous shifted bytes through SPDR/shift logic to MCU memory; map relevant control/status bits. |
| [MOD_003](MOD_003/) | Register-Level SPI Transaction and Peripheral Driver | Write a minimal register-driven read/write transaction and annotate command, address, dummy bits if applicable. |

Each module follows the [academic module template](../module_template.md). **All modules currently planned, not yet tested.** Device-specific register details must be checked against the exact hardware datasheet and revision.
