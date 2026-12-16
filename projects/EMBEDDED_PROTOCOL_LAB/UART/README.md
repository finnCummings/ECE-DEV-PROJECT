# UART — Learning Track

**Project:** [Embedded Protocol Lab](../)  
**Status:** Draft curriculum — awaiting project requirements approval  
**Module ID convention:** MOD_001 restarts inside each protocol; cite as UART-MOD-001 across projects.

## Why this track exists
Study the physical communication/control behavior, register/data path, low-level implementation, measurement and engineering tradeoffs. Labs use verified existing hardware where appropriate; [FIELDLINK](../../FIELDLINK/) results are references, **not** EPL lab completions.

## Module sequence

| Module | Topic | Target demonstration |
| --- | --- | --- |
| [MOD_001](MOD_001/) | UART Framing and Electrical Signals | Sketch the waveform for ASCII P at 9600 baud; capture/compare a real transmitted frame. |
| [MOD_002](MOD_002/) | USART Registers, Hardware Buffering and SRAM | Draw pin → shift register → UDR0 → ISR → RX ring buffer → Serial.read() → command[]; trace one byte without modifying FIELDLINK firmware. |
| [MOD_003](MOD_003/) | Polling-Based Register-Level UART Driver | Calculate baud-divider setting; implement one-byte TX/RX then a bounded PING/PONG variant in an EPL-only firmware revision. |
| [MOD_004](MOD_004/) | Interrupt-Driven UART and Ring Buffers | Replace polling RX with ISR-driven capture into an owned circular buffer; diagram interrupt and main-loop interaction. |

Each module follows the [academic module template](../module_template.md). **All modules currently planned, not yet tested.** Device-specific register details must be checked against the exact hardware datasheet and revision.
