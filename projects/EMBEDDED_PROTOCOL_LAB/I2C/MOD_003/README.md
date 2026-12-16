# I2C MOD_003 — Register-Level I²C Device Reads and Fault States

**Status:** Draft theory module — not completed  
**Project:** [Embedded Protocol Lab](../../)  
**Format:** Undergraduate-level theory only; **FIELDLINK is the practical lab**.  
**Reference:** [Theory module template](../../module_template.md)

## Learning objectives
Explain the TWI state sequence for an addressed peripheral register read, including repeated START, NACK, timeout, and bus-stuck diagnostics.

## 1. Core technical theory
Explain the fundamental electrical/hardware mechanism, associated timing or state transitions, MCU peripheral registers, and software-facing behavior. Reference an appropriate manufacturer datasheet for hardware-specific registers, addresses and limits.

## 2. Guided worked example
Solve one representative bit-level, timing, register-state or memory-movement example step by step. Show the arithmetic or byte sequence and state the assumptions.

## 3. Timing or datapath diagram
Draw the relevant signal and data path through pin/interface → peripheral logic and registers → CPU/interrupt path → SRAM and application variable where relevant. Distinguish fixed register addresses from compiler-dependent memory positions.

## 4. Code-reading exercise
Interpret a short C/C++ or pseudocode example and predict status flags, memory effects and outputs. **No firmware implementation required.**

## 5. Conceptual questions
1. What happens in hardware without CPU intervention?
2. Which registers/flags govern this operation?
3. What bytes or values move, and when?
4. How would an error in timing, electrical characteristics or configuration change the result?
5. Where might this behavior appear within FIELDLINK?

## 6. Teach-back
Explain the complete mechanism to another engineering student, draw a labeled diagram, solve one example, and analyze one code snippet. Link FIELDLINK evidence as optional real-world context, not as a requirement to complete this theory module.

- [ ] Explain terms and hardware behavior
- [ ] Solve a worked example
- [ ] Draw and explain a datapath/timing diagram
- [ ] Read and reason about C/C++ code
- [ ] Teach back accurately

**No separate hardware lab, test record, new source code, or instrument capture is required.**
