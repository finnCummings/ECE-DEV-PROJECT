# Automotive Input Protection Board

**Parent:** [JZX100 Retractable Dash Display](../../)  
**Status:** Draft — Pending Review  
**Initiated:** 2026-12-22

## Objective

Develop a reusable, serviceable automotive power-input protection PCB that protects the downstream fused distribution and DC/DC converters against reverse battery connection and specified vehicle supply disturbances. The selected buck converters advertise built-in protection, but load-dump and reverse-polarity immunity have not been demonstrated. There is currently no separate input-protection board.

## Proposed direction

Investigate the TI LM7480-Q1 automotive ideal-diode controller family, external back-to-back MOSFETs, suitable transient-voltage suppression, adjustable overvoltage protection, input/output capacitors and filtering. Select components only after defining the electrical environment, current budget, downstream voltage limits, inrush, temperature, MOSFET safe operating area and surge energy. A fuse is not a voltage clamp; a controller or TVS alone is not proof of automotive transient compliance.

The proposed interface is the switched, fused vehicle supply upstream and protected feed to the branch fuse block downstream. A separate audio isolation stage remains a requirement of the linked audio project. Final schematic, component values, PCB stack-up, enclosure, connectors and verification procedures are deferred until requirements review.

## Project records

- [Board requirements — draft v0.1](requirements.md)
- [Parent system requirements](../../requirements.md)
- [TI LM7480-Q1 datasheet](https://www.ti.com/lit/ds/symlink/lm7480-q1.pdf)

No schematic, PCB, fabricated board or test results exist yet. Do not connect unvalidated circuitry to the vehicle.
