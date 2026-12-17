# Protocol Training — Learning Requirements

**Project:** Protocol Training  
**Status:** Reviewed — Approved Initial Baseline  
**Revision:** 0.2 approved (supersedes 0.1 hands-on lab proposal)  
**Date:** 2026-12-16  
**Companion practical project:** [FIELDLINK](../FIELDLINK/)

Existing requirement identifiers `EPL-001` through `EPL-008` are retained for traceability after the project rename.

## 1. Objective

Develop undergraduate-level understanding of UART, SPI, I²C, GPIO/interrupts, timers/PWM and ADC through independent **theory modules**. FIELDLINK provides the separate practical hardware and firmware experience. Protocol Training is a structured reference and self-directed course for understanding signal timing, hardware registers, memory/data paths, C semantics and tradeoffs well enough to explain them to another engineering student.

## 2. Scope and boundary

**Within Protocol Training:** short technical lessons; hardware and protocol definitions; relevant datasheets; worked numerical/logic exercises; annotated signal and datapath diagrams; code-reading and pseudocode; conceptual checks and teach-backs.

**Within FIELDLINK, not Protocol Training:** breadboarding, soldering, electrical tests, firmware bring-up, library-to-register driver rewrites performed as practical exercises, waveform captures, hardware verification reports, and custom PCB work.

FIELDLINK records may be cross-linked when a concept is applied there. A completed FIELDLINK test does not automatically complete a theory module, and a completed theory module does not verify FIELDLINK hardware.

## 3. Approved learning requirements

| ID | Requirement | Evidence / assessment |
| --- | --- | --- |
| EPL-001 | Curriculum shall be organized as project → protocol → sequential `MOD_###` theory modules; numbering restarts per protocol. | Repository hierarchy |
| EPL-002 | Every module shall define conceptual objectives, prerequisites, and relevant technical vocabulary. | Module overview |
| EPL-003 | Each module shall explain signal behavior, protocol transactions, hardware boundaries and relevant registers or explicitly state why not applicable. | Original notes and datasheet references |
| EPL-004 | Each module shall provide at least one representative worked reasoning/calculation or code-tracing exercise. | Worked example |
| EPL-005 | Each relevant module shall include an annotated timing diagram, logical state diagram, or hardware/software datapath identifying registers, CPU, SRAM and data movement where applicable. | Diagram and explanation |
| EPL-006 | A module shall include conceptual questions and a brief teach-back that tests ability to explain the mechanism in original words. | Answers/teach-back |
| EPL-007 | Protocol Training shall not require separate hardware labs, firmware implementations, or experiment reports for module completion; link FIELDLINK practical evidence when useful. | Completion criteria and cross-reference |
| EPL-008 | Hardware-specific facts, addresses and timing assumptions shall cite the exact applicable device/datasheet; distinguish fixed peripheral addresses from illustrative SRAM storage. | Technical review |

This approved curriculum establishes theory-focused learning outcomes. Topics and assessment depth may evolve through documented revisions without adding unnecessary practical gates.

## 4. Module assessment

Module completion is based on concept explanation, accurate calculation, annotated datapath and successful code-reading/teach-back. Working prototypes and measurements are **not** requirements for Protocol Training completion. Practical engineering success remains FIELDLINK's separate verification goal.

## 5. Review checklist

- [x] Approve theory-only scope and FIELDLINK-as-practical boundary (2026-12-16).
- [x] Approve protocol → `MOD_###` organization (2026-12-16).
- [x] Approve module template and learning requirements EPL-001 through EPL-008 (2026-12-16).
- [ ] Begin first module (recommended: UART/MOD_001; curriculum approval does not indicate completion).

## 6. Change record

| Date | Revision | Decision |
| --- | --- | --- |
| 2026-12-16 | 0.1 draft | Initial independent hands-on protocol lab idea |
| 2026-12-16 | 0.2 proposed | Refocus Protocol Training on collegiate-level theory modules; FIELDLINK provides practical implementation |
| 2026-12-16 | 0.2 approved | Owner approved theory-only scope, protocol/module hierarchy, template and EPL-001–EPL-008 as initial baseline |

**Approval record:** The owner explicitly approved the proposed Protocol Training v0.2 theory curriculum on 2026-12-16. The learning requirements and theory module structure are now the approved initial baseline. Existing modules remain draft lesson outlines and are not represented as completed coursework.
