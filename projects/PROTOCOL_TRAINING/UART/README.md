# UART — Theory Curriculum

**Status:** Draft learning track — requirements pending approval  
**Companion practical project:** [FIELDLINK](../../FIELDLINK/)

## Modules

| Module | Subject | Understanding milestone |
| --- | --- | --- |
| [MOD_001](MOD_001/) | UART Framing and Electrical Signals | Decode 8N1 frames and calculate baud timing. |
| [MOD_002](MOD_002/) | USART Registers, Hardware Buffering and SRAM | Diagram UART registers, RX ring buffer and application memory. |
| [MOD_003](MOD_003/) | Polling-Based Register-Level UART Driver | Explain register initialization, status flags and polling code. |
| [MOD_004](MOD_004/) | Interrupt-Driven UART and Ring Buffers | Trace ISR, circular buffer state and foreground CPU interaction. |

## Structure

Module numbering restarts at `MOD_001` in each protocol; cross-track label `UART-MOD-001`. Each follows the [theory module template](../module_template.md): core theory, worked example, datapath and timing diagrams, code reading, concept questions and teach-back. **FIELDLINK owns physical experiments and practical verification.** No duplicate hardware labs, firmware, or measurement submissions are required to complete Protocol Training theory.

**All lessons currently drafts; none marked complete.**
