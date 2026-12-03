
# Lab 05 | Hexadecimal Seven-Segment Display

![Architecture](https://img.shields.io/badge/Architecture-PIC18F4321-blue)
![Language](https://img.shields.io/badge/Language-Assembly-brown)
![Language](https://img.shields.io/badge/Language-C-00599C)
![IDE](https://img.shields.io/badge/IDE-MPLAB_X-red)
![Hardware](https://img.shields.io/badge/Hardware-Seven_Segment_Display-green)

## Overview

This project implements a hexadecimal seven-segment display controller using the PIC18F4321 microcontroller. Four DIP switches provide a 4-bit binary input, which is decoded and displayed as a hexadecimal digit ranging from 0 to F.

The functionality is implemented in both PIC18F assembly language and embedded C using lookup-table-based decoding.

Developed as part of ECE 3301L at Cal Poly Pomona.

## Objectives

- Interface a seven-segment display with a PIC18F4321 microcontroller.
- Read four digital inputs from DIP switches.
- Convert binary input into hexadecimal display patterns.
- Implement lookup-table-based decoding.
- Utilize indirect memory addressing in assembly.
- Implement equivalent functionality in Assembly and C.
- Develop practical hardware-software integration skills.

## Technologies Used

### Software

- MPLAB X IDE
- Microchip PIC Assembler
- Microchip XC8 toolchain
- PIC18F Assembly
- Embedded C

### Hardware

- PIC18F4321 microcontroller
- PICkit programmer
- Common-anode seven-segment display
- Four DIP switches
- Current-limiting resistors
- Breadboard
- Jumper wires
- Power supply

## System Architecture

The microcontroller reads a four-bit input from PORTA, retrieves the corresponding hexadecimal segment pattern, and outputs the pattern through PORTB.

```mermaid
flowchart LR
    A[Four DIP Switches] --> B[PORTA Input]
    B --> C[4-Bit Input Mask]
    C --> D[Hexadecimal Lookup Table]
    D --> E[LATB Output]
    E --> F[Seven-Segment Display]
```

## GPIO Configuration

| Component | MCU Port | Direction | Function |
|---|---|---|---|
| DIP switches | RA0-RA3 | Input | Four-bit binary input |
| Seven-segment display | RB0-RB6 | Output | Segment control |

The original implementation uses PORTA for the switches and PORTB for the display, following the hardware configuration in the laboratory guide.

## Seven-Segment Display Configuration

The implementation utilizes a common-anode seven-segment display with active-low segment control.

- Logic LOW: Segment ON
- Logic HIGH: Segment OFF

### Segment Layout

```text
       a
     -----
  f |     | b
    |  g  |
     -----
  e |     | c
    |     |
     -----
       d
```

The lookup table provides the appropriate output pattern for each hexadecimal digit.

## Hexadecimal Lookup Table

| Binary Input | Decimal | Display | Segment Code |
|---|---:|---|---|
| 0000 | 0 | 0 | 0x40 |
| 0001 | 1 | 1 | 0x79 |
| 0010 | 2 | 2 | 0x24 |
| 0011 | 3 | 3 | 0x30 |
| 0100 | 4 | 4 | 0x19 |
| 0101 | 5 | 5 | 0x12 |
| 0110 | 6 | 6 | 0x02 |
| 0111 | 7 | 7 | 0x78 |
| 1000 | 8 | 8 | 0x00 |
| 1001 | 9 | 9 | 0x10 |
| 1010 | 10 | A | 0x08 |
| 1011 | 11 | b | 0x03 |
| 1100 | 12 | C | 0x46 |
| 1101 | 13 | d | 0x21 |
| 1110 | 14 | E | 0x06 |
| 1111 | 15 | F | 0x0E |

Lowercase representations of B and D are used to distinguish these characters from other digits on a seven-segment display.

## Assembly Implementation

The assembly implementation defines a 16-entry hexadecimal lookup table and uses table-read instructions to transfer the segment patterns into data memory.

### Memory Organization

| Address | Description |
|---|---|
| 0x70 | Lookup table copy counter |
| 0x100-0x10F | Hexadecimal segment lookup table |

The initialization routine performs the following operations:

1. Initializes the table pointer to the lookup table.
2. Configures FSR0 to point to data memory address 0x100.
3. Copies all 16 segment patterns into data memory.
4. Configures the digital input and output ports.
5. Initializes the display to its inactive state.

### Hexadecimal Conversion Subroutine

The hex2sseg subroutine uses FSR0 and PLUSW0 to retrieve the segment pattern corresponding to the four-bit input.

```asm
hex2sseg:
    lfsr    0, SSEG
    movf    PLUSW0, w, a
    return  0
```

The returned pattern is written to LATB to control the seven-segment display.

### Assembly Instructions and Registers

| Instruction or Register | Purpose |
|---|---|
| TBLPTR | Points to program memory |
| TBLRD*+ | Reads a table byte and increments the table pointer |
| TABLAT | Holds data retrieved from program memory |
| LFSR | Initializes a File Select Register |
| POSTINC0 | Accesses data memory and increments FSR0 |
| PLUSW0 | Accesses data memory using a working-register offset |
| ANDLW | Masks unwanted input bits |
| MOVFF | Transfers data between file registers |
| CALL | Executes the conversion subroutine |
| RETURN | Returns to the main program |
| BRA | Implements continuous polling |

## C Implementation

The embedded C implementation uses a 16-element array containing the same hexadecimal segment patterns as the assembly implementation.

```c
char sseg[16] =
{
    0x40, 0x79, 0x24, 0x30,
    0x19, 0x12, 0x02, 0x78,
    0x00, 0x10, 0x08, 0x03,
    0x46, 0x21, 0x06, 0x0E
};
```

The main loop continuously reads the four DIP switches and retrieves the corresponding display pattern.

```c
while (1)
{
    LATB = sseg[PORTA & 0x0F];
}
```

The bitwise AND operation ensures that only the lower four bits of PORTA are used as the lookup table index.

## Register Configuration

| Register | Configuration | Purpose |
|---|---|---|
| ADCON1 | 0xFF | Select digital operation |
| TRISA | 0xFF | Configure PORTA as input |
| TRISB | 0x00 | Configure PORTB as output |
| PORTA | Read lower four bits | Retrieve binary input |
| LATB | Write segment pattern | Control seven-segment display |
| FSR0 | 0x100 | Address lookup table in Assembly |

## Program Flow

```mermaid
flowchart TD
    A[Start] --> B[Initialize Lookup Table]
    B --> C[Configure Digital I/O]
    C --> D[Initialize Display]
    D --> E[Read PORTA]
    E --> F[Mask Lower Four Bits]
    F --> G[Retrieve Segment Pattern]
    G --> H[Write Pattern to LATB]
    H --> E
```

## Assembly vs. C

| Characteristic | Assembly | C |
|---|---|---|
| Lookup table | Explicit table transfer to data memory | Indexed C array |
| Memory access | FSR0 and PLUSW0 | Array indexing |
| Input masking | ANDLW instruction | Bitwise AND operator |
| Program structure | Main routine and subroutine | Main function and while loop |
| Output control | MOVWF LATB | Direct LATB assignment |
| Display range | 0-F | 0-F |

Both implementations demonstrate equivalent hexadecimal display control through different levels of programming abstraction.

## Expected Results

| DIP Switch Input | Expected Display |
|---|---|
| 0000 | 0 |
| 0101 | 5 |
| 1001 | 9 |
| 1010 | A |
| 1011 | b |
| 1100 | C |
| 1101 | d |
| 1110 | E |
| 1111 | F |

Both source files contain all 16 hexadecimal lookup table entries.

The original coursework received full credit. Compilation and physical hardware operation have not been independently reverified for this portfolio.

## Source Code

| File | Description |
|---|---|
| [newAsmTemplate.s](./newAsmTemplate.s) | PIC18F assembly implementation |
| [newmain.c](./newmain.c) | Embedded C implementation |

The original academic source code has been preserved without modifications.

## Build and Run

1. Open MPLAB X IDE.
2. Create a project targeting the PIC18F4321 microcontroller.
3. Add the Assembly or C source file to its respective project.
4. Configure the appropriate compiler and device settings.
5. Build the project.
6. Program the microcontroller using a compatible PICkit programmer.
7. Connect the DIP switches to PORTA.
8. Connect the common-anode seven-segment display to PORTB using appropriate current-limiting resistors.
9. Verify the output for all 16 switch combinations.

The C implementation requires the original config.h configuration header, which must be supplied separately if it is not included in the repository.

## Engineering Skills Demonstrated

- Embedded C programming
- PIC18F assembly programming
- Seven-segment display interfacing
- Hexadecimal decoding
- Lookup-table implementation
- Program and data memory access
- Indirect memory addressing
- Subroutine development
- GPIO configuration
- Bitwise operations
- Register-level programming
- Hardware-software integration

## Acknowledgments

Developed as part of ECE 3301L laboratory coursework at California State Polytechnic University, Pomona.

Collaborative academic work by David Hernandez and Julia.

## Navigation

[Return to Embedded Systems Portfolio](../README.md)
