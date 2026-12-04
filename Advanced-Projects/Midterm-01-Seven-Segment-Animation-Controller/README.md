
# PIC18F Seven-Segment Animation Controller

![Microcontroller](https://img.shields.io/badge/MCU-PIC18F-blue)
![Language](https://img.shields.io/badge/Language-C_and_Assembly-orange)
![IDE](https://img.shields.io/badge/IDE-MPLAB_X-red)
![Design](https://img.shields.io/badge/Design-Embedded_Systems-green)

## Overview

An embedded seven-segment animation controller implemented
independently in C and Assembly using a PIC18F microcontroller.

Two DIP switches select between four display operating modes,
including clockwise and counterclockwise segment animations.

The project demonstrates equivalent hardware functionality
using high-level embedded programming and low-level
Assembly instructions.

Developed as the ECE 3301 Midterm 1 project at Cal Poly Pomona.

---

## Technical Specifications

| Parameter | Specification |
|---|---|
| Microcontroller | PIC18F |
| Programming languages | C and Assembly |
| Development environment | MPLAB X IDE |
| Compiler | XC8 |
| Configured C delay frequency | 1 MHz |
| Display type | Common anode seven-segment |
| Display interface | PORTA |
| Switch inputs | RD0 and RD1 |
| Animation interval | Approximately 500 ms |
| Operating modes | 4 |

## System Architecture

```mermaid
flowchart LR
    SW["Two DIP Switches"] --> PORTD["PORTD: RD0-RD1"]
    PORTD --> MCU["PIC18F Microcontroller"]
    MCU --> MODE["Pattern Selection"]
    MODE --> DELAY["500 ms Timing"]
    DELAY --> PORTA["PORTA: RA0-RA6"]
    PORTA --> DISP["Seven-Segment Display"]
```

## Operating Modes

| RD1:RD0 | Mode | Function |
|---|---|---|
| 00 | 0 | Display off |
| 01 | 1 | Flash negative sign |
| 10 | 2 | Rotate two perimeter segments clockwise |
| 11 | 3 | Rotate two perimeter segments counterclockwise |

## Hardware Configuration

| Segment | PIC18F Pin |
|---|---|
| a | RA6 |
| b | RA5 |
| c | RA4 |
| d | RA3 |
| e | RA2 |
| f | RA1 |
| g | RA0 |

The common-anode display uses active-low logic:

- Logic 0 illuminates a segment.
- Logic 1 disables a segment.

## Animation Patterns

| Active Segments | PORTA Value |
|---|---|
| All off | 0x7F |
| g | 0x7E |
| a, b | 0x1F |
| b, c | 0x4F |
| c, d | 0x67 |
| d, e | 0x73 |
| e, f | 0x79 |
| f, a | 0x3D |

Clockwise sequence:

    AB -> BC -> CD -> DE -> EF -> FA

Counterclockwise sequence:

    FA -> EF -> DE -> CD -> BC -> AB

Each animation frame is maintained for approximately
500 milliseconds.

A complete perimeter rotation takes approximately 3 seconds.

## C Implementation

The C implementation configures the analog-capable pins
for digital operation and initializes the GPIO directions.

Switch selection is performed using a bitwise mask:

```c
#define SWITCHES (PORTD & 0x03)
#define _XTAL_FREQ 1000000
```

Conditional statements select the appropriate operating mode.

The XC8 delay function provides the animation timing:

```c
__delay_ms(500);
```

## Assembly Implementation

The Assembly implementation provides equivalent behavior
through direct register manipulation, conditional branching,
and dedicated timing subroutines.

Key instructions include:

- MOVLW and MOVWF for register assignments.
- ANDLW for switch masking.
- XORLW and BZ for conditional pattern selection.
- CALL and RETURN for delay subroutines.
- DECF and BNZ for timing loops.

The delay500ms subroutine invokes delay2550us 196 times,
providing a nominal delay of approximately 499.8 ms
before additional instruction overhead.

## Implementation Comparison

| Feature | C | Assembly |
|---|---|---|
| Mode selection | Conditional statements | Conditional branches |
| GPIO access | Register assignments | MOVLW / MOVWF |
| Timing | XC8 delay function | Nested software delay loops |
| Display patterns | Binary constants | Binary constants |
| Input handling | Polling | Polling |

Both implementations use blocking delays. Switch changes
are processed when execution returns to the main polling loop,
rather than immediately during an animation sequence.

## Functional Verification

| Test | Expected Behavior |
|---|---|
| Switches 00 | All segments disabled |
| Switches 01 | Negative sign flashes |
| Switches 10 | Clockwise perimeter rotation |
| Switches 11 | Counterclockwise perimeter rotation |
| Animation timing | Approximately 500 ms per frame |

The original assignment required a physical hardware
demonstration of both implementations.

No new hardware tests were performed for this documentation.

## Source Files

| File | Description |
|---|---|
| [seven_segment_c.c](./seven_segment_c.c) | Embedded C implementation |
| [seven_segment_assembly.s](./seven_segment_assembly.s) | Assembly implementation |

The C implementation references config.h, which must be
provided through the original project configuration.

Both implementations are preserved without functional
modifications.

## Engineering Skills Demonstrated

- Embedded C and Assembly programming
- Microcontroller register manipulation
- GPIO configuration
- Bitwise masking
- Active-low hardware interfacing
- Software timing and delay subroutines
- Conditional branching
- Sequential animation algorithms
- Hardware-oriented programming

## Academic Context

- University: Cal Poly Pomona
- Course: ECE 3301
- Assessment: Midterm 1
- Project type: Embedded systems design

The original delay routines were based on instructional
code provided by the course instructor.

## Navigation

[Return to Embedded Systems Portfolio](../../README.md)
