
# Lab 06 | Binary Adder and Seven-Segment Display

![Architecture](https://img.shields.io/badge/Architecture-PIC18F4321-blue)
![Language](https://img.shields.io/badge/Language-Assembly-brown)
![Language](https://img.shields.io/badge/Language-C-00599C)
![IDE](https://img.shields.io/badge/IDE-MPLAB_X-red)
![Hardware](https://img.shields.io/badge/Hardware-Seven_Segment_Display-green)

## Overview

This project implements a binary adder using the PIC18F4321 microcontroller. Two unsigned 3-bit numbers are entered through six DIP switches, added together, and displayed as a single hexadecimal digit on a seven-segment display.

The system supports arithmetic results ranging from 0 to 14 (0xE). Both PIC18F assembly and embedded C implementations demonstrate register-level programming, operand extraction, binary arithmetic, and hexadecimal display control.

This project builds upon the hexadecimal lookup table developed in Lab 05.

Developed as part of ECE 3301L at Cal Poly Pomona.

## Objectives

- Perform addition of two unsigned 3-bit binary numbers.
- Extract individual operands from a shared input port.
- Utilize bit masking, shifting, and register manipulation.
- Convert arithmetic results into hexadecimal display patterns.
- Interface DIP switches and a seven-segment display with a microcontroller.
- Implement equivalent functionality in Assembly and C.
- Reuse previously developed software components.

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
- Common-anode seven-segment display configuration
- Six DIP switches
- Current-limiting resistors
- Breadboard
- Jumper wires
- Power supply

## System Architecture

The microcontroller retrieves two independent binary operands from PORTD, performs addition, converts the result into a hexadecimal segment pattern, and outputs the pattern through PORTA.

```mermaid
flowchart LR
    A[Operand A Switches] --> C[PORTD]
    B[Operand B Switches] --> C
    C --> D[Operand Extraction]
    D --> E[Binary Addition]
    E --> F[Hexadecimal Lookup Table]
    F --> G[LATA Output]
    G --> H[Seven-Segment Display]
```

## GPIO Configuration

| Component | MCU Connection | Direction | Function |
|---|---|---|---|
| Operand A | RD0-RD2 | Input | First unsigned 3-bit number |
| Operand B | RD4-RD6 | Input | Second unsigned 3-bit number |
| Unused bits | RD3 and RD7 | Input | Ignored during operand extraction |
| Seven-segment display | PORTA | Output | Hexadecimal sum display |

The original implementation uses PORTA for display control instead of PORTC as described in the laboratory guide.

## Input Bit Mapping

```text
PORTD Register

Bit:    7   6   5   4   3   2   1   0
      +---+---+---+---+---+---+---+---+
      | X | B2| B1| B0| X | A2| A1| A0|
      +---+---+---+---+---+---+---+---+
            Operand B       Operand A

X = Unused bit
```

Each operand represents an unsigned integer ranging from 0 to 7.

```text
Minimum Sum = 0 + 0 = 0
Maximum Sum = 7 + 7 = 14 = 0xE
```

The system supports 64 possible input combinations and 15 distinct arithmetic results.

## Seven-Segment Display Configuration

Both implementations use active-low segment encoding consistent with a common-anode seven-segment display.

- Logic LOW: Segment ON
- Logic HIGH: Segment OFF

### Hexadecimal Lookup Table

| Decimal | Hexadecimal | Segment Code |
|---|---|---|
| 0 | 0 | 0x40 |
| 1 | 1 | 0x79 |
| 2 | 2 | 0x24 |
| 3 | 3 | 0x30 |
| 4 | 4 | 0x19 |
| 5 | 5 | 0x12 |
| 6 | 6 | 0x02 |
| 7 | 7 | 0x78 |
| 8 | 8 | 0x00 |
| 9 | 9 | 0x10 |
| 10 | A | 0x08 |
| 11 | b | 0x03 |
| 12 | C | 0x46 |
| 13 | d | 0x21 |
| 14 | E | 0x06 |
| 15 | F | 0x0E |

The complete 16-entry lookup table from Lab 05 is retained, although F is not reachable through the addition of two unsigned 3-bit operands.

## Assembly Implementation

The assembly implementation transfers the hexadecimal lookup table into data memory and uses register-level instructions to extract, add, and display the input operands.

### Memory Organization

| Address | Symbol | Description |
|---|---|---|
| 0x70 | I | Lookup table copy counter |
| 0x71 | NUMBER1 | First 3-bit operand |
| 0x72 | NUMBER2 | Second 3-bit operand |
| 0x100-0x10F | SSEG | Hexadecimal lookup table |

### Operand Extraction

The first operand is extracted using a bit mask.

```asm
movf    PORTD, w, a
andlw   0x07
movwf   NUMBER1, a
```

The second operand is extracted using a different bit mask followed by a nibble swap.

```asm
movf    PORTD, w, a
andlw   0x70
movwf   NUMBER2, a

swapf   NUMBER2, w, a
andlw   0x07
movwf   NUMBER2, a
```

### Binary Addition

The two operands are added, with the result retained in the working register.

```asm
movf    NUMBER1, w, a
addwf   NUMBER2, w, a
```

### Hexadecimal Conversion

The arithmetic result is used as an offset into the seven-segment lookup table.

```asm
hex2sseg:
    lfsr    0, SSEG
    movf    PLUSW0, w, a
    return  0
```

The returned segment pattern is written to LATA to control the display.

### Assembly Instructions

| Instruction | Purpose |
|---|---|
| TBLRD*+ | Read program memory and increment the table pointer |
| MOVFF | Transfer data between file registers |
| LFSR | Initialize a File Select Register |
| POSTINC0 | Access memory and increment FSR0 |
| ANDLW | Extract selected input bits |
| SWAPF | Exchange upper and lower nibbles |
| ADDWF | Perform binary addition |
| PLUSW0 | Access an indexed lookup table entry |
| DECFSZ | Decrement the initialization counter |
| CALL | Execute a subroutine |
| RETURN | Return to the main program |
| BRA | Implement continuous program execution |

## C Implementation

The embedded C implementation uses a 16-element lookup table and bitwise operations to process the two operands.

```c
portValue = PORTD;

number1 = portValue & 0x07;
number2 = (portValue >> 4) & 0x07;

sum = number1 + number2;

LATA = sseg[sum];
```

The program reads PORTD once per iteration, extracts both operands, performs addition, and directly indexes the lookup table using the calculated sum.

### Bitwise Operations

| Operation | Purpose |
|---|---|
| PORTD & 0x07 | Extract RD0-RD2 |
| PORTD >> 4 | Shift the upper nibble into the lower nibble |
| Shifted value & 0x07 | Extract the second 3-bit operand |
| number1 + number2 | Calculate the unsigned binary sum |
| sseg[sum] | Retrieve the hexadecimal segment pattern |

## Register Configuration

| Register | Configuration | Purpose |
|---|---|---|
| ADCON1 | 0xFF | Configure analog-capable pins for digital operation |
| CMCON | 0x07 in C implementation | Disable comparators |
| TRISD | 0xFF | Configure PORTD as input |
| TRISA | 0x00 | Configure PORTA as output |
| PORTD | Read switch states | Retrieve binary operands |
| LATA | Write segment pattern | Control seven-segment display |
| FSR0 | 0x100 during lookup | Address hexadecimal lookup table |

## Program Flow

```mermaid
flowchart TD
    A[Start] --> B[Initialize Lookup Table]
    B --> C[Configure Digital I/O]
    C --> D[Initialize Display]
    D --> E[Read PORTD]
    E --> F[Extract First Operand]
    F --> G[Extract Second Operand]
    G --> H[Add Operands]
    H --> I[Retrieve Hexadecimal Pattern]
    I --> J[Write Pattern to LATA]
    J --> E
```

## Assembly vs. C

| Characteristic | Assembly | C |
|---|---|---|
| Operand extraction | ANDLW and SWAPF | Bit masking and right shift |
| Addition | ADDWF | Addition operator |
| Lookup table | Explicit transfer into data memory | Indexed C array |
| Memory access | FSR0 and PLUSW0 | Array indexing |
| Input sampling | Separate PORTD reads | Single PORTD read |
| Output control | MOVWF LATA | Direct LATA assignment |
| Display range | 0-E | 0-E |

Both implementations demonstrate equivalent arithmetic functionality through different levels of programming abstraction.

## Expected Results

| Operand A | Operand B | Decimal Sum | Expected Display |
|---|---|---|---|
| 000 | 000 | 0 | 0 |
| 001 | 010 | 3 | 3 |
| 010 | 011 | 5 | 5 |
| 011 | 100 | 7 | 7 |
| 101 | 101 | 10 | A |
| 110 | 101 | 11 | b |
| 110 | 110 | 12 | C |
| 111 | 110 | 13 | d |
| 111 | 111 | 14 | E |

### Maximum Input Example

```text
Operand A:     111 (7)
Operand B:   + 111 (7)
              ----
Binary Sum:   1110 (14)

Hexadecimal Result: E
Segment Pattern:    0x06
```

Source code analysis confirms that the arithmetic and lookup-table indexing support the complete range of possible sums without arithmetic overflow.

The original coursework received full credit. Compilation and physical hardware functionality have not been independently reverified for this portfolio.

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
7. Connect the six DIP switches to the designated PORTD inputs.
8. Connect the seven-segment display using the appropriate PORTA pin configuration and current-limiting resistors.
9. Verify the output using multiple operand combinations.

The C implementation requires the original config.h configuration header if it is not included in the repository. Hardware pin capabilities and peripheral configuration must also be considered when reproducing the circuit.

## Engineering Skills Demonstrated

- Embedded C programming
- PIC18F assembly programming
- Unsigned binary arithmetic
- Bit masking and shifting
- Operand extraction
- Hexadecimal decoding
- Lookup-table implementation
- Indirect memory addressing
- Subroutine development
- GPIO configuration
- Register-level programming
- Software component reuse
- Hardware-software integration

## Acknowledgments

Developed as part of ECE 3301L laboratory coursework at California State Polytechnic University, Pomona.

Collaborative academic work by David Hernandez and Julia.

## Navigation

[Return to Embedded Systems Portfolio](../README.md)
