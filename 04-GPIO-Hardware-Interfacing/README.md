
# Lab 04 | GPIO and Hardware Interfacing

![Architecture](https://img.shields.io/badge/Architecture-PIC18F4321-blue)
![Language](https://img.shields.io/badge/Language-Assembly-brown)
![Language](https://img.shields.io/badge/Language-C-00599C)
![IDE](https://img.shields.io/badge/IDE-MPLAB_X-red)
![Hardware](https://img.shields.io/badge/Hardware-GPIO-green)

## Overview

This project demonstrates hardware-software integration using the PIC18F4321 microcontroller. Two DIP switches are interfaced with digital input pins to independently control two LEDs connected to digital output pins.

The functionality is implemented in both PIC18F assembly language and embedded C, demonstrating two approaches to register-level GPIO programming.

Developed as part of ECE 3301L at Cal Poly Pomona.

## Objectives

- Configure microcontroller pins as digital inputs and outputs.
- Interface DIP switches and LEDs with the PIC18F4321.
- Implement active-low LED control.
- Utilize port direction and output latch registers.
- Implement equivalent functionality in Assembly and C.
- Develop practical hardware-software integration skills.

## Technologies Used

### Software

- MPLAB X IDE
- Microchip PIC Assembler
- Embedded C
- Microchip XC8 toolchain

### Hardware

- PIC18F4321 microcontroller
- PICkit programmer
- DIP switches
- LEDs
- Current-limiting resistors
- Breadboard
- Jumper wires
- Power supply

## System Architecture

The microcontroller continuously monitors two digital inputs and updates their corresponding LED outputs.

```mermaid
flowchart LR
    A[DIP Switch C] --> B[RC1 Input]
    C[DIP Switch D] --> D[RD1 Input]
    B --> E[PIC18F4321]
    D --> E
    E --> F[RC0 Output]
    E --> G[RD0 Output]
    F --> H[LED C]
    G --> I[LED D]
```

## GPIO Configuration

| Component | MCU Pin | Direction | Function |
|---|---|---|---|
| Switch C | RC1 | Input | Controls LED C |
| Switch D | RD1 | Input | Controls LED D |
| LED C | RC0 | Output | Displays Switch C state |
| LED D | RD0 | Output | Displays Switch D state |

### LED Configuration

The LED cathodes are connected to the microcontroller output pins. This configuration implements active-low operation.

- Logic LOW: LED ON
- Logic HIGH: LED OFF

The microcontroller sinks current when an LED is illuminated.

## Functional Truth Table

| Switch C (RC1) | Switch D (RD1) | LED C | LED D |
|---|---|---|---|
| LOW | LOW | ON | ON |
| LOW | HIGH | ON | OFF |
| HIGH | LOW | OFF | ON |
| HIGH | HIGH | OFF | OFF |

Each LED operates independently according to its corresponding switch input.

## Implementation

### Assembly Implementation

The assembly program configures the digital I/O pins and continuously monitors the switch states using bit-test instructions and conditional branching.

| Instruction | Purpose |
|---|---|
| SETF | Set register bits |
| MOVLW | Load configuration values |
| MOVWF | Write configuration values to registers |
| BTFSC | Test individual input bits |
| BSF | Set an output bit |
| BCF | Clear an output bit |
| BRA | Implement conditional branching and continuous polling |

The program updates LATC and LATD based on the input states of PORTC and PORTD.

### C Implementation

The embedded C implementation provides equivalent functionality through direct assignments between input pins and output latches.

```c
while (1)
{
    LEDC = SWITCHC;
    LEDD = SWITCHD;
}
```

Because the LEDs operate in an active-low configuration, the input logic levels can be assigned directly to the corresponding output latches.

## Register Configuration

| Register | Configuration | Purpose |
|---|---|---|
| ADCON1 | 0xFF | Select digital operation |
| TRISC | 0x02 | Configure RC1 as input and RC0 as output |
| TRISD | 0x02 | Configure RD1 as input and RD0 as output |
| PORTC | Read RC1 | Retrieve Switch C state |
| PORTD | Read RD1 | Retrieve Switch D state |
| LATC | Update LATC0 | Control LED C |
| LATD | Update LATD0 | Control LED D |

## Program Flow

```mermaid
flowchart TD
    A[Start] --> B[Configure Digital I/O]
    B --> C[Initialize LED Outputs]
    C --> D[Read Switch C]
    D --> E[Update LED C]
    E --> F[Read Switch D]
    F --> G[Update LED D]
    G --> D
```

## Assembly vs. C

| Characteristic | Assembly | C |
|---|---|---|
| Abstraction | Low-level | Higher-level |
| Register access | Direct instructions | Register bit fields |
| Control flow | Conditional branches | Continuous while loop |
| Hardware control | Register-level | Register-level |
| Functionality | GPIO control | Equivalent GPIO control |

Both implementations demonstrate direct interaction with microcontroller hardware while illustrating differences in programming abstraction and readability.

## Functional Validation

Source code analysis confirms that both implementations match all four required switch and LED combinations.

The original coursework received full credit. Physical hardware operation and compilation have not been independently reverified for this portfolio.

## Source Code

| File | Description |
|---|---|
| [newAsmTemplate.s](./newAsmTemplate.s) | PIC18F assembly implementation |
| [newmain.c](./newmain.c) | Embedded C implementation |

The original academic source code has been preserved without modifications.

## Build and Run

1. Open MPLAB X IDE.
2. Create a project targeting the PIC18F4321.
3. Add the Assembly or C implementation to its respective project.
4. Configure the appropriate compiler and device settings.
5. Build the project.
6. Connect the PICkit programmer.
7. Program the microcontroller.
8. Connect the DIP switches and LEDs.
9. Verify all four input combinations against the truth table.

The C implementation requires the original config.h configuration header, which must be supplied separately if it is not included in the repository.

## Engineering Skills Demonstrated

- Embedded C programming
- PIC18F assembly programming
- General-purpose input/output (GPIO)
- Hardware-software integration
- Register-level programming
- Digital circuit interfacing
- Active-low LED control
- Bit manipulation
- Breadboard prototyping
- Microcontroller programming

## Acknowledgments

Developed as part of ECE 3301L laboratory coursework at California State Polytechnic University, Pomona.

Collaborative academic work by David Hernandez and Julia.

## Navigation

[Return to Embedded Systems Portfolio](../README.md)
