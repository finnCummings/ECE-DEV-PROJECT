# Embedded Protocol Lab — System Requirements

**Project:** Embedded Protocol Lab (EPL)  
**Status:** Draft — Pending Review  
**Revision:** 0.1  
**Date:** 2026-12-16  
**Related project:** [FIELDLINK](../FIELDLINK/) (hardware-sharing only; separate milestones)

## 1. Objective

Develop practical, explainable understanding of embedded hardware interfaces and software drivers through focused experiments using accessible microcontroller and peripheral hardware. Preserve source code, signal timing, register/memory datapaths, raw data, observations, and teach-back explanations as independent learning evidence.

## 2. Scope

**In scope (proposed):**
- UART/USART, SPI, I²C/TWI, GPIO/interrupts, timers/PWM and ADC concepts.
- Pin-level signals, registers, status flags, polling, interrupts, buffering, memory addresses, and peripheral drivers.
- Working demonstrations using Arduino Nano and suitable existing hardware; comparisons with Arduino library abstractions and register-level code.
- Diagrams and repeatable measurement using Analog Discovery 3, logic analysis, or other suitable instrumentation.
- C/C++ learning with LC-3 conceptual comparisons where helpful.

**Out of scope:**
- Replacing FIELDLINK's application milestones or delaying its LoRa integration.
- Claiming a completed FIELDLINK experiment demonstrates an untested custom driver.
- A full graphical UI, diagnostic engine, new radio protocol, robot motion, or PCB as prerequisites for learning protocols.
- Requiring register-level implementation of every FIELDLINK feature.

## 3. Proposed requirements

| ID | Requirement | Verification |
| --- | --- | --- |
| EPL-001 | Each lab experiment shall identify the device, hardware configuration, protocol, and learning objective. | Review experiment record |
| EPL-002 | Each experiment shall explain its electrical interface and relevant signal/frame or transaction timing. | Diagram and/or annotated capture |
| EPL-003 | Each implemented peripheral experiment shall identify its hardware registers, relevant flags, and data path to/from application memory. | Register/datapath diagram cross-checked against device manual |
| EPL-004 | Experimental source code shall be archived with a configuration and executable demonstration or explicit failure record. | Code and measured output |
| EPL-005 | Performance/behavior assertions shall be tied to test evidence; distinguish observed values from illustrative addresses and assumptions. | Test report review |
| EPL-006 | At least one experiment per protocol topic shall include a short written teach-back of how data travels through hardware and software. | Teach-back review |
| EPL-007 | Shared hardware use shall not modify FIELDLINK's verified baseline without separate review and regression testing. | Firmware/configuration tracking |
| EPL-008 | Where a library and lower-level implementation are compared, both shall use documented equivalent stimuli and acceptance criteria. | Comparative test plan/results |

These IDs are proposed local project conventions, subject to owner review.

## 4. Interfaces and safety constraints

- Use existing hardware where technically suitable. Confirm exact Nano model, peripheral variant, datasheet and voltage compatibility before connecting external devices.
- Do not connect 5 V and 3.3 V signaling without checking specified input/output levels and protection needs.
- Fit required radio antennas before RF transmission and follow regional frequency/power limits.
- Do not treat peripheral register addresses as locations within ordinary SRAM: document memory-mapped I/O separately.
- Capture actual variable addresses only when supported by a linker map, debugger, or instrumented program; otherwise use labeled illustrations.

## 5. Learning deliverables

For each approved topic, aim for a small, working physical demonstration, an original code file, a timing or datapath diagram, an evidence-backed report, and a concise teach-back. Scope each experiment small enough to fit alongside FIELDLINK development.

## 6. Review decisions

- [ ] Approve **Embedded Protocol Lab** as a separate project name and scope.
- [ ] Approve proposed requirement IDs and experiment record format.
- [ ] Decide first experiment (recommended: UART registers/data path, using the FIELDLINK TST-001 Nano as a reference).
- [ ] Decide whether lower-level programming begins with polling or interrupts (recommended: polling first).
- [ ] Choose when to adopt MSP430 or ESP32, based on current equipment and learning needs rather than a forced platform change.

## 7. Traceability and project boundary

All EPL experiments begin **not tested**. Existing FIELDLINK TST-001 evidence remains under [FIELDLINK's test report](../FIELDLINK/systems/communications/tests/TST-001_uart/test_report.md). No EPL verification is inferred from it.

## 8. Change notes

| Date | Revision | Change |
| --- | --- | --- |
| 2026-12-16 | 0.1 draft | Create independent protocol-learning project proposal to share hardware while leaving FIELDLINK delivery milestones unaffected |

**Approval gate:** This document is a proposal only. Review and approve before adding implementation code, architecture, or tests under this new project.
