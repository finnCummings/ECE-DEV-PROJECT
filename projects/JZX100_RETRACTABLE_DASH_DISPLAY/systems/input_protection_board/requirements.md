# Automotive Input Protection Board — Requirements

**Parent project:** JZX100 Retractable Dash Display  
**Document status:** Draft — Pending Review  
**Revision:** 0.1  
**Date:** 2026-12-22  
**Related architecture:** `architecture.md` (after review)

## 1. System Objective

Provide a modular automotive front end for protected distribution to display, audio and motor branches. Verify electrical protection independently before vehicle integration. The board is not a 5 V regulator or a substitute for correctly sized fuses, safe wiring or audio isolation.

## 2. Scope

**In scope:** reverse polarity protection, automotive overvoltage/load-dump and transient immunity, current and inrush characterization, noise mitigation, thermal behavior, safe interruption/recovery, connectorized KiCad design and documented verification.

**Out of scope:** ECU/SRS power circuits, battery charging, audio galvanic isolation implementation, motor control and downstream 5 V conversion (parent/related projects). No unvalidated PCB installation in the car.

## 3. Functional Requirements

| ID | Requirement | Verification | Priority |
| --- | --- | --- | --- |
| IPB-001 | The board shall deliver power to the intended accessory distribution during defined normal input and load conditions. | Controlled supply/load sweep | Must |
| IPB-002 | The board shall prevent damaging reverse-battery voltage at its protected output under the defined test profile. | Controlled reverse-polarity test in suitable facility | Must |
| IPB-003 | The board shall limit or disconnect downstream power during defined overvoltage/load-dump events without exposing downstream loads to damaging voltage/time combinations. | Ratings analysis and qualified transient testing | Must |
| IPB-004 | The board shall withstand applicable positive and negative vehicle supply transients within agreed test profiles. | Qualified transient testing | Must |
| IPB-005 | The board shall limit or tolerate startup inrush and recover predictably after supply interruption or a protective disconnect. | Load and power-interruption testing | Must |
| IPB-006 | The board shall support coordinated upstream and branch overcurrent protection without compromising wiring ratings. | Fuse coordination and controlled fault review | Must |
| IPB-007 | The protected distribution shall meet defined rail/noise and thermal budgets under representative simultaneous loads. | Load, ripple, thermal and integration testing | Must |

## 4. Nonfunctional Requirements and Constraints

| ID | Constraint | Acceptance criteria | Verification |
| --- | --- | --- | --- |
| IPB-008 | Electrical environment | Nominal 12 V; exact normal range, jump-start, reverse battery, crank and applicable ISO 7637-2/ISO 16750-2 profiles TBD; no compliance claim until tested. | Requirements and standards review |
| IPB-009 | Protection coordination | Downstream maximum input voltage, tolerances, transient energy and expected load current determine trip point, TVS, FET ratings and fuse coordination. Exact values TBD. | Calculation and design review |
| IPB-010 | Thermal and loss | No component exceeds derated limits; voltage drop, power dissipation, ambient limits and current budget TBD. | Thermal test |
| IPB-011 | Mechanical serviceability | Secure keyed connections, strain relief, enclosure insulation, accessible replacement and documented polarity; dimensions TBD. | Inspection |
| IPB-012 | Verification integrity | Record board revision, BOM, schematic, test setup, instrument limits, input/output waveforms, temperatures and pass/fail criteria. | Evidence review |

## 5. Interfaces and Dependencies

| Interface | Candidate / constraint |
| --- | --- |
| Upstream | Vehicle accessory source through a source-side fuse and existing 12 V master switch; DC switch rating, inrush, wire and fuse ratings TBD. Protect the switch and upstream wiring by appropriate ratings and placement. |
| Downstream | Six-circuit ATC/ATO distribution candidate; display buck, audio supply, motor branch and spare positions. Branch and total load current TBD. |
| Protection components | TI LM7480-Q1 family and external MOSFETs, suitably rated TVS, threshold network, capacitors/filter and connectors are candidates; evaluate manufacturer's reference design, worst-case tolerances, surge energy, safe operating area, thermal and layout requirements. |
| Converters | PlusRoc PR4A071, nominal 12/24 V to 5 V at advertised 5 A max; actual input limits, efficiency, protection and sustained output under dashboard conditions require verification. |
| Bench equipment | Digilent AD3 for safe low-voltage ripple/FFT testing, suitable current-limited source and loads; qualified automotive transient equipment/facilities required for surge immunity. |

## 6. Requirement Decomposition

The board supports parent PWR-002, PWR-003, PWR-004 and PWR-005. Passing the PCB tests alone does not verify the entire power distribution, audio noise, motor behavior or safe installation.

## 7. Verification and Traceability

Proposed test sequence; all remain **Not tested**. Detailed procedures after approval. Tests 001–005 can initially characterize converters on a suitably protected bench source without claiming the input-protection PCB exists.

| Test ID | Objective | Requirements | Status |
| --- | --- | --- | --- |
| PWR-TST-001 | Verify converter output and polarity | IPB-001/007 | Not tested |
| PWR-TST-002 | Characterize rail ripple/noise with AD3 | IPB-007 | Not tested |
| PWR-TST-003 | Measure load regulation and efficiency | IPB-001/007/010 | Not tested |
| PWR-TST-004 | Thermal endurance under representative loads | IPB-007/010 | Not tested |
| PWR-TST-005 | Motor-induced disturbances, resets and unintended movement | IPB-005/007 | Not tested |
| PWR-TST-006 | Validate board reverse-polarity, overvoltage, transients and recovery using appropriate facilities | IPB-002–006/008–009 | Not tested |
| PWR-TST-007 | Integrated protected distribution, branch loads and fuse/wire/switch review | IPB-001/005–007/011 | Not tested |
| PWR-TST-008 | Safe shutdown and eventual vehicle integration after reviews and all relevant bench validation | IPB-001/005/007/011 | Not tested |

Initial proposed downstream benchmarks (subject to review): 4.75–5.25 V rails, ripple under 100 mV p-p (audio goal under 50 mV p-p), at least 85% converter efficiency at a defined representative load, 60-minute load endurance with safe temperatures, no resets or unintended actuation, and no audible engine-correlated whine from the separately isolated audio system under defined conditions. These are targets, not measurements or protection certification. Final input voltage thresholds and surge acceptance must follow actual component ratings and applicable vehicle profiles.

## Educational and Evidence Objectives

Automotive power electronics, MOSFET selection, transient suppression, fuse coordination, KiCad schematic/PCB capture, layout and thermal analysis, bench measurements, systematic failure isolation and repeatable engineering verification.

## 8. Open Engineering Decisions

- [ ] Establish actual input environment and downstream regulator ratings; specify protection thresholds and applicable pulse profiles.
- [ ] Confirm total sustained and peak current, motor stall current, inrush, switch DC rating, wire and fuse sizing.
- [ ] Evaluate LM7480-Q1 variant, MOSFETs, TVS energy rating, thermal limits, filtering and fault strategy.
- [ ] Decide controlled recovery behavior and assess whether motor regenerative energy needs independent suppression.
- [ ] Locate appropriate surge test facilities; do not create vehicle load-dump events or use AD3 as transient source.
- [ ] Define connector, enclosure, PCB dimensions and BOM after review.
- [ ] Preserve separate audio isolation requirements and check signal/ground paths.

## 9. Change Notes

| Date | Revision | Change | Reason |
| --- | --- | --- | --- |
| 2026-12-22 | 0.1 | Initial draft | Record missing automotive input protection as a dedicated dashboard subproject. |

## 10. References

- [Engineering Guide](../../../../ENGINEERING_GUIDE.md)
- [Parent requirements](../../requirements.md)
- [TI LM7480-Q1 product page](https://www.ti.com/product/LM7480-Q1)
- [TI LM7480-Q1 datasheet](https://www.ti.com/lit/ds/symlink/lm7480-q1.pdf)
- [TI automotive power protection reference design](https://www.ti.com/tool/TIDA-01167)
