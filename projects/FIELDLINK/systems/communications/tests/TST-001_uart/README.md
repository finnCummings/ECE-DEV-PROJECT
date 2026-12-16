# TST-001 — Wired UART: Implementation and Engineering Reflection

**Project:** [FIELDLINK](../../../../README.md)  
**Test:** TST-001 — UART PING/PONG  
**Test date:** 2026-12-15  
**Reflection recorded:** 2026-12-16  
**Outcome:** CLOSED — wired command-response successful (100/100 automated exchanges); see the [test report](test_report.md) for exact evidence and recorded historical limitations.

## Why this experiment matters

TST-001 was intentionally the smallest end-to-end communication experiment we could construct: transmit a message from a Windows laptop to an Arduino Nano over its USB serial interface, receive an expected response, handle malformed input safely, and verify behavior repeatedly. We wanted to isolate byte transport and command parsing **before introducing LoRa**. Doing so gave us a known-working reference for TST-002 and exposed several software/embedded-hardware concepts we need to understand in greater depth.

This README captures **why we changed the implementation and our development approach**. It is not a substitute for the [test plan](test_plan.md), [formal report](test_report.md), or [raw data](tst001_results.csv).

## How the firmware evolved

| Iteration | Implementation | Observation / reason for next change |
| --- | --- | --- |
| 1. Serial TX smoke test | `Serial.begin(9600)`; print `FIELDLINK READY` once per second | Confirmed the Nano was executing code and transmitting readable text to the PC. Did **not** establish PC-to-Nano reception. Preserved as a [preliminary observation](2026-12-15_preliminary_tx_observation.md). |
| 2. One-character echo | `Serial.available() > 0` -> `Serial.read()` -> `Serial.write()` | Confirmed bidirectional byte transfer, but only echoed individual characters without interpreting a complete command. |
| 3. PING/PONG parser | Bounded `char command[16]` array; append characters until `'\\n'`; use `'\\0'` and `strcmp(command, "PING")`; send `PONG` or `ERR` | Turned a byte stream into a simple newline-delimited command protocol. Introduced arrays, index/size bounds, string termination, and comparison. Initial overflow logic reset the insertion index too early. |
| 4. Discard-until-newline recovery | Added `bool discardingCommand` and ignored remaining bytes after detecting an oversized line | Prevented the tail of an invalid oversized input from being misinterpreted as a new, valid command. Manual testing confirmed an oversized message returns `ERR` and the next separate `PING` still produces `PONG`. |
| 5. Automated verification | Python/pySerial loop sent 100 `PING\\n` commands and logged responses/times to CSV | Made test results repeatable and measurable rather than relying only on the Serial Monitor. All 100 logged responses matched `PONG`. |
| 6. Recovery check | USB disconnect/reconnect and manual `PING` / invalid-command / `PING` checks | Tested whether the command interface returned to expected operation after a restart. The observed responses were `PONG`, `ERR`, `PONG`. |

**Example of the discovered parser issue:** With the original overflow-reset code, an overlong line such as `ABCDEFGHIJKLMNOXPING\\n` could produce an `ERR` and then a false `PONG` because `PING` was accidentally interpreted as a new command. The improved parser retains its discarding state until the newline, then begins the next command cleanly.

## The hardware/software boundary we uncovered

The most important learning question was: **Where does each character actually go?**

For a typical ATmega328P-based classic Nano running Arduino `Serial`, the receive path is conceptually:

```text
PC application (Arduino Serial Monitor / Python)
    |
    | USB data
    v
Nano board USB-to-UART converter
    |
    | electrical UART frames (start bit / data bits / stop bit)
    v
ATmega328P UART peripheral (USART0)
    |  hardware shift/receive buffering and UDR0 data-register interface
    v
Arduino serial library receive handler
    |  copies arriving bytes into its software RX ring buffer in SRAM
    v
Serial.available()  -> number of unread buffered bytes
Serial.read()       -> retrieves one unread byte
    |
    v
receivedCharacter   -> local C/C++ variable (compiler manages storage)
    |
    v
command[index]      -> global array in SRAM (16 char elements)
    |
    | newline delimiter found; append NUL
    v
strcmp(command, "PING") == 0
    |
    v
Serial.print("PONG\\n") -> UART TX -> USB converter -> PC
```

The **UART peripheral register is not the same as either software buffer**. The physical receiver assembles bits into bytes; the library manages unread bytes; the application accumulates bytes into a message before checking their meaning.

### Memory and register distinctions

| Component | Where / how stored | Responsibility |
| --- | --- | --- |
| `UDR0` | Hardware UART data-register interface, memory-mapped at ATmega328P data address **0x00C6** | CPU interface to received and transmitted bytes; hardware-defined side effects |
| Arduino RX buffer | Separate library-managed SRAM storage (often a 64-byte allocated ring buffer on classic Nano AVR builds) | Hold unread bytes while the application does other work |
| `receivedCharacter` | C/C++ local variable; may be placed in a CPU register or SRAM depending on compilation | Temporarily hold one byte obtained with `Serial.read()` |
| `command[16]` | Global, 16 consecutive bytes in SRAM | Preserve a bounded newline-delimited message to compare |
| `index`, `discardingCommand` | Program variables (global storage in this firmware) | Track insertion location and whether an oversized command is being discarded |
| `"PING"` literal and firmware | Program image / literal data (exact storage and access depend on compiler and target) | Reference for command matching and program behavior |

On the classic ATmega328P, SRAM spans data addresses **0x0100 to 0x08FF**. The *specific SRAM addresses* of `command` and the Arduino receive buffer **were not measured**; they depend on the compiled image. The fixed UART register address is a hardware specification. A concrete linker map or debugger trace would be needed to establish the actual addresses of compiled program variables.

**LC-3 connections:** a `char[]` is conceptually related to `.BLKW` (but Nano characters are 8 bits, LC-3 words 16 bits); a zero-terminated C string resembles `.STRINGZ`; `command[index]` corresponds to base-address + offset memory access; `strcmp(...) == 0` resembles checking whether subtraction of known and received values equals zero. LC-3 keyboard/data registers similarly demonstrate memory-mapped I/O.

## Why our development strategy changed

TST-001 showed us two things at once:

1. **A library-based implementation is valuable.** Arduino's `Serial` API let us get a working UART baseline quickly and automate verification. That baseline is useful for isolating LoRa-specific problems in TST-002.
2. **Functionality is not the same as understanding.** We realized that being able to call `Serial.read()` is different from being able to explain baud generation, the UART receiver, `UDR0`, status flags, interrupts, library buffering, RAM addresses, and the electrical signal itself.

Rather than either avoiding abstraction forever or stopping FIELDLINK progress until every low-level concept is mastered, we chose **two independent, parallel projects**:

- **FIELDLINK:** concentrate on delivering a working, verifiable communications platform, making practical use of common industry-standard modules and reliable libraries where appropriate.
- **[Embedded Protocol Lab](../../../../../EMBEDDED_PROTOCOL_LAB/):** use compatible hardware for dedicated study of UART, SPI, I²C, GPIO, timers, ADC, polling, interrupts, peripheral registers, memory paths, and custom drivers, with original code and teach-back datapath diagrams.

These projects share **equipment and lessons**, not automatic verification claims. A custom low-level driver is not adopted into FIELDLINK without testing it against an existing working baseline.

### Why hardware development moves forward sooner

Much of FIELDLINK's future distinctive behavior—its integration rules, message processing, diagnostics and supported protocol adapters—can evolve in software. Therefore we do not need to postpone all physical craftsmanship until software architecture is finished.

We can build an **attractive, maintainable module-based development prototype** as the power, logic levels and interfaces are established: neat soldered perfboard/headers, suitable connectors, labeled wires, accessible debug connections, reliable mounting, and eventually an enclosure. We can capture verified wiring in **KiCad schematics early**. A later custom PCB can incorporate lessons about requirements and actual hardware constraints.

This is not permission to guess electrical specifications or skip safety checks. Radio supply current, UART logic voltage, antenna requirements, MCU resources, connectors and other physical constraints must be verified before assembly. Modules should stay replaceable where feasible.

## Test evidence and open limitations

- [Formal test report](test_report.md) — 100/100 logged valid responses; manual invalid-command, oversized-input and reconnect observations; timing interpretation.
- [As-executed test plan](test_plan.md) — procedure and criterion-by-criterion status.
- [Automated test script](test_UART_100.py) — actual user-uploaded Python/pySerial source.
- [100-trial CSV](tst001_results.csv) — actual user-uploaded results (the host measured response times; these are not bare-MCU execution times).
- [UART parser firmware](tst001_uart.ino) — **exact operator-supplied original source** (uploaded as `test_UART_100.ino`); compiled binary and board settings not archived.
- [Early transmit observation](2026-12-15_preliminary_tx_observation.md).

TST-001 produced **100/100 correct PONG responses in one automated run**. This does **not** prove error-free behavior in every environment or validate RF communication. The original sketch source is now archived. The standalone no-newline criterion was not performed on the wired setup, but a later manual check passed through TST-002 LoRa; this does not alter the wired evidence. **TST-001 is closed without further testing; remaining details are known historical limitations.**

## Decisions carried into the next milestone

- Start [TST-002 bidirectional LoRa](../TST-002_lora/test_plan.md) from the verified wired UART baseline.
- Keep a small, visible sequence of physical milestones and explicit electrical verification gates.
- Progress soldering, module mounting and KiCad schematic work as soon as tested circuits justify it.
- Use [Embedded Protocol Lab](../../../../../EMBEDDED_PROTOCOL_LAB/) to revisit and reimplement the hidden hardware mechanisms, without blocking FIELDLINK.
- Continue recording **what changed, why, the tradeoffs, and measured outcomes**, not just source code that happens to compile.

> **Engineering reflection:** A successful prototype is the beginning of understanding, not the end. We can keep building toward a useful system while investigating the hardware underneath it in focused, independently testable experiments.
