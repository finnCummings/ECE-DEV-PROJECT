# Embedded Protocol Lab — Curriculum Module Template

**Status:** Template for draft curriculum, not an executed experiment.

## Academic lab sequence
1. **Learning outcomes:** observable explain/calculate/diagram/implement/verify abilities; prerequisites and device/model assumptions.
2. **Lecture / theory:** electrical signals, relevant standards, timing/framing, peripheral architecture, memory-mapped registers, C operations. Cite original datasheet/manual revision for hardware-specific details.
3. **Pre-lab:** circuit/safety checks; predict signal levels, registers, timing and expected bytes; identify possible failure states.
4. **Datapath exercise:** annotate pin/physical interface → peripheral shift/data/status/control registers → CPU/interrupt → software SRAM buffer → application. Draw both TX and RX where applicable. Include expected timing diagram and address table.
5. **Implementation lab:** minimal library-based demonstration when useful; then original register-level code in its own lab firmware; do not modify FIELDLINK's verified baseline.
6. **Verification:** predeclared acceptance criteria, scope/instrument settings, expected versus actual, raw evidence, uncertainties, failures and retests.
7. **Post-lab / teach-back:** explain precisely what each register and byte does; answer questions; reflect on tradeoffs and why implementation changed.

## Recommended folder once executed
```text
PROTOCOL/MOD_###/
├── README.md               # approved lab brief + status
├── notes.md                # original lecture and prelab work
├── datapath.md             # diagrams and memory-map notes
├── src/                    # original source code
├── tests/                  # plan, verification and report
└── evidence/               # captures, logs, photos, measurements
```
Create optional folders only when real content exists. Keep *test IDs* distinct from *learning module IDs*. Cross-project FIELDLINK baselines may be linked but are not EPL evidence.

## Completion rubric
- [ ] Explain the physical/protocol behavior and solve one representative timing or data problem.
- [ ] Draw a correct signal, register and SRAM datapath; label data direction and addresses honestly.
- [ ] Implement the module objective in original source on actual verified hardware.
- [ ] Record repeated observation(s), meaningful negative cases and measured-versus-expected results.
- [ ] Provide a teach-back and reflection that explains design decisions and limitations.
- [ ] Link code, diagrams and raw evidence; mark **Completed** only after verification.

## Academic inspiration
Original curriculum design informed by:
- University of Texas at Austin, Embedded Systems: Shape The World — https://users.ece.utexas.edu/~valvano/edX/syllabus.html
- University of Toledo EECS 3100 outcomes — https://www.utoledo.edu/engineering/electrical-engineering-computer-science/current-students/syllabi/eecs-3100-microsystems-design.html
- Iowa State CprE 288 lecture/lab sequence — https://class.ece.iastate.edu/cpre288/lecture.asp
- UNSW DESN2000 technical labs — https://webcms3.cse.unsw.edu.au/DESN2000/26T2/outline

Curriculum assignments are original proposals, not university course materials or equivalent university credit.
