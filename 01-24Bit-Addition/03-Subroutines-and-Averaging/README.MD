
# Lab 03 | Subroutines and Array Averaging

![Architecture](https://img.shields.io/badge/Architecture-PIC18F-blue)
![Language](https://img.shields.io/badge/Language-Assembly-brown)
![IDE](https://img.shields.io/badge/IDE-MPLAB_X-red)

## Overview

This project implements array summation and integer averaging using PIC18F assembly language. The program utilizes a dedicated subroutine, indirect memory addressing, loop-based accumulation, and bitwise operations to calculate the integer average of eight input values.

Developed as part of ECE 3301L at Cal Poly Pomona.

## Objectives

- Implement modular assembly programming using subroutines.
- Utilize File Select Registers for indirect memory addressing.
- Traverse consecutive memory locations using pointer incrementation.
- Implement loop-based arithmetic operations.
- Perform integer division using bit rotations.
- Utilize CALL and RETURN instructions for program control.

## Technologies Used

- PIC18F microcontroller architecture
- PIC18F Assembly
- MPLAB X IDE
- Microchip PIC Assembler

## System Design

The main program initializes eight unsigned 8-bit values in consecutive memory locations. The FSR1 register points to the beginning of the array, allowing the sum8 subroutine to retrieve and accumulate each value.

After returning from the subroutine, the main program divides the accumulated value by eight using three right rotations with the carry flag cleared before each operation.

### Program Flow

```mermaid
flowchart TD
    A[Initialize Input Array] --> B[Initialize FSR1]
    B --> C[Call sum8 Subroutine]
    C --> D[Clear Accumulator and Initialize Counter]
    D --> E[Read and Accumulate Array Value]
    E --> F[Decrement Counter]
    F --> G{Counter Equals Zero?}
    G -->|No| E
    G -->|Yes| H[Return to Main Program]
    H --> I[Perform Three Right Shifts]
    I --> J[Final Average Stored in Memory]
    J --> K[Stop]
```

## Memory Organization

| Address | Description | Initial Value |
|---|---|---|
| 0x00 | Loop counter | 8 during summation |
| 0x50 | Input X1 | 1 |
| 0x51 | Input X2 | 2 |
| 0x52 | Input X3 | 3 |
| 0x53 | Input X4 | 4 |
| 0x54 | Input X5 | 5 |
| 0x55 | Input X6 | 6 |
| 0x56 | Input X7 | 7 |
| 0x57 | Input X8 | 8 |
| 0x60 | Accumulator and final result | Initialized by sum8 |

## Implementation

### Main Program

The main program performs the following operations:

1. Initializes eight input values using FSR0 and POSTINC0.
2. Configures FSR1 to point to the beginning of the array.
3. Calls the sum8 subroutine.
4. Divides the accumulated result by eight.
5. Retains the final integer average at memory location 0x60.
6. Enters a stationary loop.

### Summation Subroutine

The sum8 subroutine initializes an accumulator and an eight-iteration loop counter.

Each iteration retrieves an input value through POSTINC1, adds it to the accumulator, and decrements the loop counter.

The subroutine returns to the main program after processing all eight values.

### Assembly Instructions

| Instruction | Purpose |
|---|---|
| LFSR | Initialize a File Select Register |
| MOVLW | Load a literal into the working register |
| MOVWF | Store the working register value |
| MOVF | Retrieve a register value |
| POSTINC0 | Access memory and increment FSR0 |
| POSTINC1 | Access memory and increment FSR1 |
| CLRF | Clear a register |
| ADDWF | Accumulate input values |
| DECFSZ | Decrement loop counter and skip when zero |
| CALL | Execute a subroutine |
| RETURN | Return from a subroutine |
| BCF | Clear the carry flag |
| RRCF | Rotate right through carry |
| BRA | Control program execution |

## Expected Results

The original program initializes the following input array:

```text
X = [1, 2, 3, 4, 5, 6, 7, 8]
```

The summation is calculated as:

```text
Z = 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8
Z = 36
```

Integer averaging is performed through three successive right shifts:

| Operation | Binary | Decimal |
|---|---|---|
| Initial sum | 00100100 | 36 |
| First right shift | 00010010 | 18 |
| Second right shift | 00001001 | 9 |
| Third right shift | 00000100 | 4 |

The expected final memory output is:

```text
0x60 = 0x04
```

The division remainder is discarded.

## Implementation Notes

The original implementation uses an 8-bit accumulator and is suitable for input arrays whose cumulative sum does not exceed 255.

The original academic submission has been preserved without modifications. Expected results are based on source code analysis.

## Source Code

| File | Description |
|---|---|
| [lab3_prelab.S](./lab3_prelab.S) | PIC18F assembly implementation of array summation and integer averaging |

## Build and Run

1. Open MPLAB X IDE.
2. Create a compatible PIC18F assembly project.
3. Add the provided assembly source file.
4. Configure the target microcontroller.
5. Build the project and start a debugging session.
6. Inspect memory locations 0x50 through 0x57.
7. Verify the final result at memory location 0x60.

## Engineering Skills Demonstrated

- Embedded systems programming
- Modular assembly programming
- Subroutine implementation
- Indirect memory addressing
- Pointer-based array traversal
- Loop control
- Bitwise arithmetic
- Register-level programming
- Microcontroller architecture

## Contributors

- David Hernandez
- Julia (Lab Partner)

## Navigation

[Return to Embedded Systems Portfolio](../README.md)
