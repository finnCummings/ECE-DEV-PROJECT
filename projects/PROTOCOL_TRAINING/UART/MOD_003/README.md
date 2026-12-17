# UART MOD_003 — Polling-Based Register-Level UART Driver

**Status:** Draft theory module — not completed  
**Format:** Conceptual instruction, calculation, datapath analysis, and teach-back. FIELDLINK is the practical laboratory.  
**Template:** [Theory module template](../../module_template.md)

## Learning objectives

Configure baud and UART enable bits; use TX-ready/RX-ready status to transmit and receive without Arduino Serial; explain polling tradeoffs.

## Core lecture

Explain the electrical signals and protocol operations, frame/transaction or register timing, relevant hardware control/status/data registers, interrupt behavior and CPU/SRAM interface as applicable. Use the exact microcontroller/peripheral datasheet to ground hardware-specific claims.

## Worked example

Analyze this scenario **on paper, without a separate lab**: Calculate baud-divider setting; implement one-byte TX/RX then a bounded PING/PONG variant in an Protocol Training-only firmware revision.

Trace the expected states, bits, addresses, flags and software effects step by step. Note what a library call hides.

## Required diagram

Draw the physical interface and relevant timing, then annotate the hardware peripheral, data/status/control registers, CPU/interrupt path, SRAM and application-level data movement. Mark exact hardware addresses versus unknown compiler-assigned variable addresses.

## Code-reading exercise

Read a short register-level C/C++ example or pseudocode; explain bitmasks, changes in status flags and data movement. Writing/running code is optional.

## Conceptual assessment

1. What does the physical interface do autonomously, and what does CPU software do?
2. Which registers or buffering stages hold the data at each point?
3. What timing, addressing or configuration error could affect operation?
4. How would you detect the problem using a datasheet or timing diagram?
5. Where could this mechanism be applied in FIELDLINK?

## Teach-back and completion

Explain the mechanism in original words, produce one correctly annotated datapath/timing diagram, solve one representative example and trace one C/C++ snippet. No test reports, new firmware or instrument captures are required. Link relevant [FIELDLINK](../../../FIELDLINK/) work only as optional practical context.

- [ ] Explain terminology and physics
- [ ] Solve worked example
- [ ] Draw datapath and timing
- [ ] Trace code
- [ ] Teach back clearly

**Theory completion is independent of practical verification.**
