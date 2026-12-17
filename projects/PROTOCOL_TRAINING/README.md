# Protocol Training

**Status:** Approved theory curriculum (requirements v0.2); module lessons not yet completed  
**Parent workspace:** [ECE Development Project](../../README.md)  
**Practical companion:** [FIELDLINK](../FIELDLINK/)

## Purpose

Learn *why and how* embedded communication and microcontroller peripherals function through undergraduate-level lessons, diagrams, datasheet interpretation, worked calculations and teach-back questions. **Protocol Training is theory-focused. FIELDLINK is the practical laboratory** where engineering hardware, soldering, firmware, KiCad and verification actually happen.

The projects have different completion criteria: Protocol Training modules are completed through understanding; FIELDLINK milestones are completed through tested functionality.

## Curriculum organization

```text
PROTOCOL_TRAINING/
├── README.md
├── requirements.md
├── module_template.md
├── UART/
│   ├── README.md
│   └── MOD_001/ ...
├── SPI/
├── I2C/
├── GPIO_INTERRUPTS/
├── TIMERS_PWM/
└── ADC/
```

Module numbering restarts at `MOD_001` inside each protocol. For cross-project discussion, use qualified identifiers such as `UART-MOD-001`.

## Protocol tracks

- [UART](UART/) — serial framing, USART registers and buffering, polling, interrupts.
- [SPI](SPI/) — synchronous transfers, modes, shift registers and driver theory.
- [I²C](I2C/) — open-drain bus, addressing, ACK/NACK, TWI states and faults.
- [GPIO / interrupts](GPIO_INTERRUPTS/) — digital I/O, polling, debouncing, interrupts.
- [Timers / PWM](TIMERS_PWM/) — prescalers, counters, compare, PWM and input capture.
- [ADC](ADC/) — conversion theory, references, sampling registers, calibration.

## Every module teaches

1. Learning objectives and prerequisites.
2. Core theory, key terminology, and underlying hardware mechanisms.
3. Worked example with calculations or traced bytes.
4. Original datapath and/or timing diagram.
5. C/C++ code-reading and register interpretation.
6. Concept checks, a short teach-back and reflection.
7. Optional link to the FIELDLINK feature where the theory is applied.

No module requires separate experiments, test reports, working firmware, measurements, or hardware purchases. Those activities belong in FIELDLINK; module pages may *reference* FIELDLINK results without confusing theory comprehension with implementation verification.

See [approved theory module template](module_template.md) and [requirements v0.2](requirements.md).

## Review boundary

**Owner approval recorded 2026-12-16:** Requirements v0.2 and the protocol → `MOD_###` curriculum structure are approved. Curriculum folders remain **teaching outlines**, not completed coursework. FIELDLINK's D03 approval is separate.
