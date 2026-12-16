# UART — Learning Track

**Project:** [Embedded Protocol Lab](../)  
**Status:** Draft curriculum — awaiting project requirements approval  
**Module ID convention:** MOD_001 restarts inside each protocol; cite as UART-MOD-001 across projects.

## Why this track exists
Study signal/protocol theory, register/datapath mechanics, code interpretation, and hardware/software tradeoffs. **FIELDLINK is the practical lab**, with real firmware and hardware verification tracked there.

## Module sequence

| Module | Topic | Theory outcome |
| --- | --- | --- |
| [MOD_001](MOD_001/) | UART Framing and Electrical Signals | Sketch the waveform for ASCII P at 9600 baud; explain the expected waveform and decode its bits. |
| [MOD_002](MOD_002/) | USART Registers, Hardware Buffering and SRAM | Draw pin → shift register → UDR0 → ISR → RX ring buffer → Serial.read() → command[]; trace one byte without modifying FIELDLINK firmware. |
| [MOD_003](MOD_003/) | Polling-Based Register-Level UART Driver | Calculate baud-divider setting; trace register-level TX/RX pseudocode and explain how it would reproduce PING/PONG. |
| [MOD_004](MOD_004/) | Interrupt-Driven UART and Ring Buffers | Analyze an interrupt-driven ring buffer and diagram its interaction with the main loop. |

Each module follows the [academic module template](../module_template.md). **All modules are proposed theory lessons, not yet marked complete.** Device-specific register details must be checked against the exact hardware datasheet and revision.
