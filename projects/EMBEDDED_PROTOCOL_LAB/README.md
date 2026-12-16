# Embedded Protocol Lab (EPL)

**Status:** Project proposal — requirements pending owner review  
**Parent workspace:** [ECE Development Project](../../README.md)  
**Related but independent project:** [FIELDLINK](../FIELDLINK/)

## Purpose

Learn embedded-system fundamentals deeply enough to **explain, implement, measure, and draw the datapath** of real peripheral operations. Use existing development boards, radios, test instruments, and other FIELDLINK-compatible hardware when available; the learning experiments are **not FIELDLINK deliverables**.

The motivating distinction is intentional:

- **FIELDLINK:** build and verify a functional reusable communications/integration platform at a practical pace using appropriate libraries and established modules.
- **Embedded Protocol Lab:** investigate the layers those libraries hide; learn peripheral registers, software buffers, interrupts, electrical signals, memory and C/C++ implementation by controlled experiments.

A working FIELDLINK implementation may serve as a **known-good reference** for a lab experiment, but changes or experimental firmware in this project must not be silently substituted into FIELDLINK.

## Learning outcomes (proposed)

- Explain physical signals, bus timing, framing, electrical limits and protocol roles.
- Follow individual bytes from pins through peripheral registers, SRAM, application data structures, and back.
- Read a chip datasheet and distinguish verified register addresses from linker-assigned SRAM addresses.
- Develop and compare library-based, polling, and interrupt-driven code when appropriate.
- Draw a signal/wiring diagram, hardware/software datapath, and memory map for each experiment.
- Use the Analog Discovery 3 or suitable test instruments to corroborate waveforms and timing.
- Explain each implementation aloud or in writing without relying on copied examples.

## Possible topic sequence (not an approved implementation plan)

1. UART/USART: framing, baud, polling, hardware data/status/control registers, ISR-driven RX, ring buffers.
2. GPIO and interrupts: digital input/output registers, edges, interrupt service routines.
3. SPI: clock, chip select, shift registers, simultaneous TX/RX, mode/clock polarity/phase.
4. I²C/TWI: addressing, start/stop, ACK/NACK, pull-ups and bus transactions.
5. Timers/PWM: counters, compare registers, timing and duty cycle.
6. ADC: sampling, conversion registers, reference and measurement buffering.

## Reusable experiment record (after requirements approval)

Each experiment should include:
- **Question and learning objective**
- **Device and datasheet revision**
- **Wiring and electrical constraints**
- **Bit/frame or transaction timing**
- **Register and memory diagram**
- **Original code** (library baseline and lower-level alternative if relevant)
- **Observed data** (logic trace, timing, terminal log, measurements)
- **Verification and failure analysis**
- **Teach-back** (what happens, one step at a time)

Experiment IDs and source folders will be introduced after the scope and [requirements](requirements.md) are reviewed. Existing [templates](../../templates/) can be reused.

## Independence and shared equipment

The two projects can **reuse the same physical Arduino Nano, LoRa modules, USB/UART interface, breadboards, instruments and sensors**. They do not need identical firmware or synchronized schedules. Document which project firmware is flashed and which wiring is installed before a test. Preserve each project's own source, raw results and pass/fail records.

No protocol lab experiment is claimed as completed here. The [TST-001 wired UART results](../FIELDLINK/systems/communications/tests/TST-001_uart/test_report.md) are a FIELDLINK baseline, not evidence that an EPL register-level driver has been built.

## Next action

Review the [draft requirements](requirements.md). Following the [Engineering Guide](../../ENGINEERING_GUIDE.md), architecture and laboratory implementation begin after the owner approves the initial project scope.
