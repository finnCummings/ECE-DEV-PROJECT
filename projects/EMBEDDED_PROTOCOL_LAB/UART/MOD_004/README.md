# UART MOD_004 — Interrupt-Driven UART and Ring Buffers

**Status:** Draft teaching plan — not started  
**Project:** Embedded Protocol Lab  
**Prerequisite:** Previous module(s) in this track, or equivalent knowledge; verify hardware before wiring.  
**Academic structure:** [Module template](../../module_template.md)

## 1. Learning objectives
Explain interrupt vector, interrupt service routine, volatile/shared state, ring-buffer head/tail, overflow and atomicity.

## 2. Lecture and pre-lab
- Review the signal/transaction behavior, timing and required electronics.
- Identify the relevant C operators, program memory, peripheral registers, hardware flags and datasheet sections before writing code.
- Calculate expected electrical levels, bytes and timing; document assumptions and predictions.

## 3. Hardware and safety
Nano and scope/logic capture; working polling lab as reference.

Record exact device versions, manufacturer reference documentation, supplies, voltage/logic limits, pin mapping and test equipment settings. No unverified electrical connections.

## 4. Datapath and design exercise
Replace polling RX with ISR-driven capture into an owned circular buffer; diagram interrupt and main-loop interaction.

Draw distinct physical-signal, peripheral-register and CPU/SRAM/application flows as applicable. Label every register, data direction and byte transfer. Do not invent linker-assigned SRAM addresses.

## 5. Laboratory implementation
Replace polling RX with ISR-driven capture into an owned circular buffer; diagram interrupt and main-loop interaction.

Start with a minimal verified baseline; implement the targeted feature in original C/C++ and describe hardware-specific configuration. EPL firmware is independent of FIELDLINK firmware.

## 6. Test plan and evidence
Inject bursts and overlength messages; measure loss/overflow/recovery; compare behavior to polling.

Document acceptance criteria before running the experiment. Include measured values, raw capture/log locations, failures, corrective actions and limitations.

## 7. Submission / completion deliverables
ISR datapath, tested firmware, buffer state walkthrough and fault-injection report.

### Teach-back prompts
1. What are the physical inputs and outputs and when do bits/values change?
2. Which register or memory location receives/transmits the data at each boundary?
3. What does the CPU perform and what happens autonomously in peripheral hardware?
4. What behavior would change if a status flag, bit rate, wiring condition or timing assumption were wrong?
5. How did you demonstrate that your result matches the expected behavior?

### Completion checklist
- [ ] Pre-lab predictions and datasheet references
- [ ] Accurate signal and register/memory datapath
- [ ] Working original code and recorded hardware configuration
- [ ] Repeatable measurements and failure/negative case
- [ ] Written teach-back and reflection
- [ ] Evidence linked; marked completed only after execution

**Do not claim this lab was performed.** This is the proposed assignment for future independent execution.
