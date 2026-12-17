# Protocol Training — Theory Module Template

**Status:** Approved curriculum template (Protocol Training requirements v0.2, owner approval 2026-12-16).

## Purpose

A self-directed, collegiate-level **theory course** to complement, not duplicate, the practical engineering work in [FIELDLINK](../FIELDLINK/). These are learning modules, not separate hardware labs or test plans.

## Standard academic module format

1. **Learning objectives and prerequisites** — what the student should be able to explain, calculate, analyze, and diagram.
2. **Core theory and vocabulary** — physical layer, timing, framing, register functions, relevant C semantics, hardware/software boundaries, and datasheet references.
3. **Guided worked example** — solve a representative timing, register, bitmask, transaction, or memory-flow problem step by step.
4. **Datapath / timing-diagram exercise** — draw signals → peripheral logic/registers → CPU/interrupts → SRAM and software layers; distinguish fixed hardware addresses from compiler-assigned ones.
5. **Code-reading / pseudocode exercise** — interpret existing C/C++ or datasheet examples and predict behavior; writing code is optional and **not** a completion requirement.
6. **Knowledge checks** — conceptual questions, calculations, explain-the-bug scenarios, and a brief teach-back written in the student's own words.
7. **Application link** — identify where the theory appears in FIELDLINK, and link its independent evidence when available; FIELDLINK's verification is not an Protocol Training module test.

## Lean folder model

```text
PROTOCOL/
├── README.md
├── MOD_001/
│   ├── README.md       # syllabus, lecture, worked examples, checks
│   └── datapath.md     # optional original diagrams
└── MOD_002/
    └── README.md
```

A theory module needs no `src/`, `tests/`, `evidence/`, instrument captures, lab reports, or standalone physical experiment. FIELDLINK owns the hardware assembly, firmware development and verification records. Link to its work instead of duplicating evidence.

## Mastery rubric

- [ ] Define terms and explain causal mechanisms without relying on Arduino-library descriptions alone.
- [ ] Correctly derive a representative timing, transaction, bitmask, or memory result.
- [ ] Draw and annotate the relevant timing and register/CPU/SRAM datapath.
- [ ] Read a short C/C++ snippet and predict hardware or memory consequences.
- [ ] Complete a teach-back and identify one applicable FIELDLINK example.

Mark modules as **Theory complete** when these criteria are met. FIELDLINK implementation status is tracked separately.

## University inspiration

Original module organization informed by:
- UT Austin, Embedded Systems: Shape the World — https://users.ece.utexas.edu/~valvano/edX/syllabus.html
- University of Toledo EECS 3100 learning outcomes — https://www.utoledo.edu/engineering/electrical-engineering-computer-science/current-students/syllabi/eecs-3100-microsystems-design.html
- Iowa State CprE 288 course/lab sequencing — https://class.ece.iastate.edu/cpre288/lecture.asp
- UNSW DESN2000 — https://webcms3.cse.unsw.edu.au/DESN2000/26T2/outline

These are curriculum inspirations, not reproduced course material or university credit.
