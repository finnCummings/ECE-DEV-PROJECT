# UART MOD_001 — UART Framing and Electrical Signals

**Status:** Draft theory module — not yet completed  
**Project:** [Protocol Training](../../)  
**Format:** Undergraduate-level theory, worked examples, datapath exercises and teach-back; no independent hardware lab required.  
**Module guide:** [Theory module template](../../module_template.md)

## 1. Learning outcomes

Explain asynchronous serial, common ground, TX/RX, idle level, baud and 8N1; calculate bit/frame durations and LSB-first order.

By the end of the module, be able to articulate the role of the hardware, predict its data movement, and explain related C/C++ code without relying on a black-box library.

## 2. Core theory and vocabulary

Study the relevant protocol/electrical behavior, packet or bit timing, peripheral logic, control/status/data registers, memory or interrupt behavior, and C concepts. Read the applicable MCU manufacturer's datasheet chapter and note the device model and revision.

**Key distinctions:** wire signal versus protocol meaning; hardware register versus ordinary SRAM; peripheral autonomous action versus CPU instruction; library abstraction versus low-level behavior.

## 3. Worked example (theory only)

Sketch the waveform for ASCII P at 9600 baud; interpret or sketch/compare a real transmitted frame.

Work through the expected bits, states, register actions, relevant equations, and memory transfers on paper or in notes. If a real-hardware experiment was previously performed in FIELDLINK, you may use it as an example, but do not need to repeat it to finish this module.

## 4. Datapath and timing-diagram exercise

Draw the applicable **physical signals → peripheral hardware/shift logic → data/status/control registers → CPU/interrupt path → SRAM/software buffers → application**. Include the reverse direction if meaningful. Label exact addresses only when supported by a device datasheet or compiled memory map.

## 5. C/C++ code-reading and register analysis

Trace a short example or pseudocode using the protocol's control/status/data registers. Explain bit masks, flags, reads/writes, timeouts or interrupts as applicable. **Running or authoring firmware is optional and not required for Protocol Training completion.**

## 6. Concept questions

1. What physical event begins and ends a transaction or peripheral operation?
2. What is handled by dedicated hardware and what must the CPU/software manage?
3. Which registers and memory locations are involved, and which actions cause data to move?
4. What would change if timing, flags, addressing, voltage, or configuration were incorrect?
5. How would this theory appear in a FIELDLINK subsystem?

**Analysis prompt:** Decode a measured UART frame and compare measured bit time with 1/9600 s.

## 7. Teach-back and completion

Explain the complete mechanism step by step as if teaching another EE student. Submit a short original explanation with a timing/datapath diagram and at least one worked reasoning example.

**Suggested theory artifact:** Annotated 8N1 timing diagram, signal interpret or sketch or clearly marked simulation, written byte decode.

### Mastery checklist

- [ ] Explain core concepts and terminology correctly
- [ ] Solve a worked timing, transaction, register or memory example
- [ ] Draw and annotate the relevant timing/datapath diagram
- [ ] Predict a C/C++ or pseudocode snippet's result
- [ ] Answer concept questions and write a clear teach-back
- [ ] Optionally link an application in [FIELDLINK](../../../FIELDLINK/)

**Completion status is independent of FIELDLINK's hardware/firmware test results.** No experiment or instrument capture is required for this module.
