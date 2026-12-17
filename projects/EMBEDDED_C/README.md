# Embedded C

I’m preparing for ECE 306 by writing C on my computer, then configuring MSP430FR2355 peripherals directly and verifying their behavior with an Analog Discovery 3.

## [Two-wheel robot](applications/two_wheel_robot/)

The robot is the hardware platform for motor control, PWM, sensor filtering and line following. Preserve the [Arduino baseline](applications/two_wheel_robot/motor_ctrl.ino) while developing register-level C firmware. [FIELDLINK](../FIELDLINK/) provides wireless commands and telemetry. The existing demonstration is operator-reported. Formal tests remain planned.

## Planned experiments

Test IDs are local to Embedded C. All experiments are planned.

| Tests | Focus | Evidence |
| --- | --- | --- |
| TST-001–005 | Integer types, control flow, pointers, arrays, command parsing without stdio, bitmasks | Repeatable host tests and boundary cases |
| TST-006–008 | Interrupts, voltage dividers and discrete MOSFET H-bridges | Event traces, measured divider voltages and simulated switching states |
| TST-009–013 | GPIO, clocks, Timer_B interrupts, hardware PWM and switch debounce | Timing captures and button event counts |
| TST-014–016 | ADC, SAC DAC and IR sensor filtering | Voltage comparisons and raw versus filtered samples |
| TST-017–018 | Bidirectional motor control and PID line following | Motor response and tracking error |
| TST-019–020 | eUSCI_A UART and ESP32 ESP-AT | Command and response logs |

Before powering the motor bridge, verify safe startup states, gate timing and dead time against the selected MOSFETs and circuit.

## First experiment · TST-001

Predict the result of converting 0, 1, 255, 256 and 257 from uint16_t to uint8_t. Write a C program using stdint.h to check each prediction. Record the compiler, build command and observed values. Pass when all five values match the expected unsigned conversion and the build produces no warnings.

## TI references

- [MSP430FR2355 datasheet](https://www.ti.com/lit/ds/symlink/msp430fr2355.pdf) — SLASEC4D for pin functions and interrupt vectors.
- [Family user's guide](https://www.ti.com/lit/ug/slau445/slau445.pdf) — SLAU445I chapters 8, 3, 14, 21, 20 and 22 for GPIO, clocks, Timer_B, ADC, SAC and UART.
