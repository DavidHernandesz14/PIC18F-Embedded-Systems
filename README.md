
# PIC18F Embedded Systems Portfolio

![Architecture](https://img.shields.io/badge/Architecture-PIC18F4321-blue?style=for-the-badge)
![C](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge)
![Assembly](https://img.shields.io/badge/Language-Assembly-brown?style=for-the-badge)
![MPLAB](https://img.shields.io/badge/IDE-MPLAB_X-red?style=for-the-badge)
![Projects](https://img.shields.io/badge/Projects-9-success?style=for-the-badge)
![Embedded Systems](https://img.shields.io/badge/Embedded-Systems-purple?style=for-the-badge)

## Overview

A comprehensive collection of embedded systems projects developed using the Microchip PIC18F4321 microcontroller.

This portfolio demonstrates practical experience in low-level programming, microcontroller architecture, peripheral configuration, digital and analog signal processing, hardware interfacing, interrupt-driven programming, and actuator control.

Projects are implemented using PIC18F Assembly and Embedded C within the MPLAB X development environment.

The collection progresses from fundamental register-level arithmetic to integrated embedded systems involving analog-to-digital conversion, LCD driver development, and PWM-based motor control.

Developed as part of ECE 3301L at California State Polytechnic University, Pomona.

## Project Highlights

| Category | Technologies and Concepts |
|---|---|
| Microcontroller Architecture | PIC18F4321, registers, data memory |
| Low-Level Programming | Assembly, instruction sets, indirect addressing |
| Embedded Software | C, functions, modular programming |
| Digital Interfacing | GPIO, switches, LEDs, pushbuttons |
| Analog Interfacing | ADC, voltage dividers, analog comparators |
| Interrupts | External interrupts, ISRs, edge detection |
| Display Systems | Seven-segment displays, BCD, HD44780 LCD |
| Peripheral Drivers | LiquidCrystal driver extension |
| Motor Control | PWM, Timer2, CCP peripherals |
| Hardware Integration | Transistors, optocouplers, external decoders |

## Project Directory

Each project folder contains detailed technical documentation, system architecture, implementation explanations, expected results, and original source files where applicable.

| Lab | Project | Language | Key Concepts |
|---|---|---|---|
| 01 | [24-Bit Binary Addition](./01-24Bit-Addition/) | Assembly | Multi-byte arithmetic, carry propagation |
| 03 | [Subroutines and Averaging](./03-Subroutines-and-Averaging/) | Assembly | Indirect addressing, subroutines, memory |
| 04 | [GPIO Hardware Interfacing](./04-GPIO-Hardware-Interfacing/) | Assembly & C | Digital I/O, switches, LEDs |
| 05 | [Hexadecimal Seven-Segment Display](./05-Hexadecimal-Seven-Segment-Display/) | Assembly & C | Lookup tables, hexadecimal decoding |
| 06 | [Binary Adder and Seven-Segment Display](./06-Binary-Adder-Seven-Segment-Display/) | Assembly & C | Bit masking, arithmetic, display control |
| 07 & 08 | [Comparator and Interrupt-Driven I/O](./07-08-Comparator-and-Interrupt-IO/) | Assembly & C | LM339, polling, external interrupts |
| 09 | [ADC-Based Digital Voltmeter](./09-ADC-Digital-Voltmeter/) | C | ADC, voltage measurement, packed BCD |
| 10 | [LCD Signed Integer Counter](./10-LCD-Signed-Integer-Counter/) | C | LCD drivers, debouncing, integer formatting |
| 12 | [PWM DC Motor Speed Control](./12-PWM-DC-Motor-Speed-Control/) | C / Lecture Firmware | PWM, ADC integration, motor interfacing |

## Featured Projects

### ADC-Based Digital Voltmeter

A digital voltage measurement system utilizing the PIC18F4321 integrated 10-bit ADC.

- Measures analog voltages from 0 to 5 V.
- Converts ADC readings using integer arithmetic.
- Rounds measurements to the nearest tenth of a volt.
- Generates packed BCD output through PORTB.
- Interfaces two external 7447 seven-segment decoders.

[View Digital Voltmeter Project](./09-ADC-Digital-Voltmeter/)

### Analog Comparator and Interrupt-Driven I/O

A comparative study of continuous polling and interrupt-driven embedded software architectures.

- Interfaces an external LM339 analog comparator.
- Implements equivalent functionality in Assembly and C.
- Configures external INT1 hardware interrupts.
- Implements dynamic rising-edge and falling-edge selection.
- Demonstrates interrupt service routines and event-driven programming.

[View Comparator and Interrupt Project](./07-08-Comparator-and-Interrupt-IO/)

### LCD-Based Signed Integer Counter

An interactive embedded application utilizing a modified LiquidCrystal driver.

- Interfaces a 16x2 HD44780-compatible LCD.
- Extends the original driver with a reusable print_int() function.
- Supports positive and negative integer representation.
- Implements increment, decrement, and reset functionality.
- Uses software debouncing and button-release detection.
- Separates application logic from peripheral communication.

[View LCD Counter Project](./10-LCD-Signed-Integer-Counter/)

### PWM-Based DC Motor Speed Control

An embedded actuator-control laboratory integrating analog input acquisition and hardware-generated PWM.

- Utilizes AN0 for analog input acquisition.
- Explores CCP2 PWM generation.
- Demonstrates duty-cycle and frequency calculations.
- Examines transistor-based and optocoupler motor interfaces.
- Applies ADC measurements to variable-speed motor control using instructor-provided firmware.

[View PWM Motor Control Project](./12-PWM-DC-Motor-Speed-Control/)

## Embedded Systems Learning Progression

```mermaid
flowchart TD
    A[Register-Level Programming] --> B[Multi-Byte Arithmetic]
    B --> C[Subroutines and Memory Addressing]
    C --> D[Digital GPIO Interfacing]
    D --> E[Lookup Tables and Display Control]
    E --> F[Analog Comparator Interfacing]
    F --> G[Polling and External Interrupts]
    G --> H[Analog-to-Digital Conversion]
    H --> I[LCD Driver Integration]
    I --> J[PWM and Motor Control]
```

## Hardware Platform

### PIC18F4321 Microcontroller

The PIC18F4321 serves as the primary hardware platform throughout this portfolio.

The projects explore the following microcontroller capabilities:

- 8-bit microcontroller architecture
- Register-level programming
- Program and data memory
- File Select Registers
- Indirect addressing
- Digital GPIO
- Internal oscillator configuration
- External hardware interrupts
- Integrated analog-to-digital conversion
- Capture/Compare/PWM peripherals
- Timer peripherals
- Device configuration bits

### External Hardware

| Component | Application |
|---|---|
| DIP switches | Binary operand input |
| Pushbuttons | User-controlled digital input |
| LEDs | Digital output and signal monitoring |
| Seven-segment displays | Numerical and hexadecimal display |
| LM339 comparator | Analog voltage comparison |
| 7447 decoders | BCD-to-seven-segment decoding |
| Potentiometers | Adjustable analog voltage generation |
| HD44780 LCD | Character and numerical display |
| Transistors | Motor switching interface |
| Optocouplers | Electrical isolation concepts |
| DC motor / computer fan | PWM-based actuator control |
| Breadboards and resistors | Circuit prototyping |

## Development Environment

| Technology | Purpose |
|---|---|
| MPLAB X IDE | Embedded software development |
| Microchip XC8 | Embedded C compilation |
| PIC Assembler | Assembly language development |
| PICkit Programmer | Microcontroller programming |
| PIC18F Assembly | Low-level hardware control |
| Embedded C | Application and peripheral development |
| Git | Source code version control |
| GitHub | Project documentation and portfolio organization |
| Mermaid | Technical architecture and flow diagrams |

## Technical Skills

### Programming

- Embedded C
- PIC18F Assembly
- Register-level programming
- Bitwise operations
- Multi-byte arithmetic
- Lookup-table implementation
- Subroutine development
- Integer arithmetic
- Numerical formatting
- Indirect memory addressing
- Modular software development

### Microcontroller Peripherals

- General-purpose input/output (GPIO)
- Analog-to-digital converters (ADC)
- External hardware interrupts
- Interrupt service routines (ISR)
- Capture/Compare/PWM modules
- Timer peripherals
- Internal oscillator configuration
- Configuration registers

### Hardware and Circuit Interfacing

- Digital input and output circuits
- Active-low and active-high signals
- Pull-up resistors
- Mechanical pushbutton debouncing
- Voltage divider circuits
- Analog comparator interfacing
- Seven-segment display interfacing
- BCD encoding and decoding
- Parallel LCD communication
- Transistor switching
- PWM motor control

### Software Engineering

- Peripheral driver extension
- Software component reuse
- Application and driver separation
- Polling and event-driven architectures
- Technical documentation
- Source code organization
- System architecture diagrams
- Functional requirements analysis
- Hardware-software integration

## Repository Structure

```text
PIC18F-Embedded-Systems/
|
|-- 01-24Bit-Addition/
|-- 03-Subroutines-and-Averaging/
|-- 04-GPIO-Hardware-Interfacing/
|-- 05-Hexadecimal-Seven-Segment-Display/
|-- 06-Binary-Adder-Seven-Segment-Display/
|-- 07-08-Comparator-and-Interrupt-IO/
|-- 09-ADC-Digital-Voltmeter/
|-- 10-LCD-Signed-Integer-Counter/
|-- 12-PWM-DC-Motor-Speed-Control/
|
+-- README.md
```

## Getting Started

To explore or reproduce the projects:

1. Clone this repository.

```bash
git clone https://github.com/DavidHernandez14/PIC18F-Embedded-Systems.git
```

2. Install MPLAB X IDE and the Microchip XC8 toolchain.
3. Select the desired laboratory project.
4. Review its individual README.
5. Create an MPLAB X project targeting the PIC18F4321.
6. Import the corresponding source and configuration files.
7. Configure the required compiler, linker, and hardware settings.
8. Build and program the microcontroller.
9. Assemble the appropriate external circuit.
10. Compare the observed behavior against the documented expected results.

Assembly and C implementations should be built as separate projects when applicable.

Some projects may require original configuration headers, linker settings, instructor-provided firmware, or additional hardware documentation.

## Project Documentation

Each laboratory is documented to highlight its engineering objectives and technical implementation.

Individual project documentation includes, where applicable:

- Project overview
- Engineering objectives
- Technical specifications
- Hardware requirements
- GPIO configuration
- Software architecture
- Register configuration
- Implementation explanations
- Source code excerpts
- Mathematical calculations
- Program flow diagrams
- Expected results
- Build instructions
- Engineering skills demonstrated

## Academic Context

| Information | Details |
|---|---|
| Institution | California State Polytechnic University, Pomona |
| Department | Electrical and Computer Engineering |
| Course | ECE 3301L |
| Platform | Microchip PIC18F4321 |
| Laboratories Represented | 10 |
| Documented Project Folders | 9 |
| Programming Languages | Assembly and C |

The original laboratory submissions received full academic credit.

The original academic source code has been preserved for historical and educational purposes. Portfolio documentation was added to explain the engineering concepts, software implementation, and hardware integration demonstrated throughout the course.

Compilation, electrical timing, and physical hardware performance have not been independently reverified for every portfolio entry.

## Contributors

### David Hernandez

- Embedded systems programming
- Microcontroller peripheral configuration
- Hardware and software integration
- Collaborative laboratory implementation
- Portfolio organization and technical documentation

GitHub: [DavidHernandez14](https://github.com/DavidHernandez14)

### Julia

- Laboratory collaborator
- Collaborative embedded systems implementation
- Hardware and software experimentation

## Acknowledgments

- California State Polytechnic University, Pomona
- Electrical and Computer Engineering Department
- Dr. Rafi — ECE 3301L laboratory instructor
- Microchip Technology — PIC18F architecture and development tools
- Anas Salah Eddin — Original LiquidCrystal driver

Original course materials, instructor-provided firmware, and third-party components retain their respective authorship and applicable licensing terms.

## Usage and Attribution

This repository documents collaborative academic coursework and is intended for educational and professional portfolio purposes.

Third-party drivers and instructor-provided materials remain subject to their original permissions and licensing terms.

## Connect

**David Hernandez**

[GitHub Profile](https://github.com/DavidHernandez14)

---

*From register-level programming to integrated embedded hardware control.*
