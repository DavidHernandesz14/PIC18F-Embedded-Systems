
# Lab 01 | 24-Bit Addition

![Architecture](https://img.shields.io/badge/Architecture-PIC18F-blue)
![Language](https://img.shields.io/badge/Language-Assembly-brown)
![IDE](https://img.shields.io/badge/IDE-MPLAB_X-red)

## Overview

This project implements 24-bit addition using PIC18F assembly language. Because the PIC18F uses an 8-bit data architecture, the algorithm performs sequential byte-level addition with carry propagation to support multi-byte arithmetic.

Developed as part of ECE 3301L at Cal Poly Pomona.

## Objectives

- Implement 24-bit arithmetic on an 8-bit microcontroller.
- Utilize direct memory addressing.
- Manage carry propagation between individual bytes.
- Store arithmetic results in designated memory locations.
- Perform arithmetic without loops or indirect addressing.

## Technologies Used

- PIC18F microcontroller architecture
- PIC18F Assembly
- MPLAB X IDE
- Microchip PIC Assembler

## System Design

The program divides two 24-bit operands into three 8-bit values and performs addition beginning with the least significant byte.

```text
Operand A:    F1 91 B5
Operand B:    07 A2 04
              --------
Result:       F9 33 B9
```

### Program Flow

```mermaid
flowchart TD
    A[Initialize Operands] --> B[Add Low Bytes]
    B --> C[Add Middle Bytes with Carry]
    C --> D[Add High Bytes with Carry]
    D --> E[Result Stored in Memory]
```

## Memory Organization

| Address | Description | Initial Value | Expected Final Value |
|---|---|---|---|
| 0x20 | Operand A - High Byte | F1 | F1 |
| 0x21 | Operand A - Middle Byte | 91 | 91 |
| 0x22 | Operand A - Low Byte | B5 | B5 |
| 0x50 | Operand B - Low Byte | 04 | B9 |
| 0x51 | Operand B - Middle Byte | A2 | 33 |
| 0x52 | Operand B - High Byte | 07 | F9 |

Operand A remains unchanged, while Operand B is overwritten with the calculated result.

## Implementation

| Instruction | Purpose |
|---|---|
| MOVLW | Load literal into working register |
| MOVWF | Store working register value |
| MOVF | Retrieve register value |
| CLRF | Clear register |
| ADDWF | Perform byte-level addition |
| ADDWFC | Perform addition with carry |

The initial addition uses ADDWF, while subsequent operations use ADDWFC to propagate the carry flag.

## Expected Results

- Operand A: `0xF191B5`
- Operand B: `0x07A204`
- Expected result: `0xF933B9`

The expected memory output is:

```text
0x50 = 0xB9
0x51 = 0x33
0x52 = 0xF9
```

The arithmetic was verified through manual code review. Build and debugger results have not been independently verified.

## Source Code

| File | Description |
|---|---|
| [lab1_submission.s](./lab1_submission.s) | PIC18F assembly implementation |

## Build and Run

1. Open MPLAB X IDE.
2. Create a compatible PIC18F assembly project.
3. Add the assembly source file.
4. Configure the target device and program memory settings.
5. Build the project and start a debugging session.
6. Inspect memory addresses 0x50 through 0x52.

## Engineering Skills Demonstrated

- Embedded systems programming
- Multi-byte arithmetic
- Register-level programming
- Carry flag management
- Direct memory addressing
- Microcontroller architecture

## Contributors

- David Hernandez
- Julia (Lab Partner)

## Navigation

[Return to Embedded Systems Portfolio](../README.md)
