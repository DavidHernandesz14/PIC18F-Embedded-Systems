
# PIC18F Analog Input Digital Calculator

![Microcontroller](https://img.shields.io/badge/MCU-PIC18F4321-blue)
![Language](https://img.shields.io/badge/Language-Embedded_C-orange)
![IDE](https://img.shields.io/badge/IDE-MPLAB_X-red)
![ADC](https://img.shields.io/badge/ADC-10_Bit-green)
![Arithmetic](https://img.shields.io/badge/Arithmetic-32_Bit-purple)

## Overview

An embedded digital calculator implemented using the
PIC18F4321 microcontroller and C programming.

Two potentiometers provide adjustable analog inputs that
are converted into signed integers using the onboard ADC.

DIP switches select addition, subtraction, or multiplication,
while a character LCD displays the operands and calculated result.

The implementation includes custom LCD control functions
and 32-bit arithmetic to prevent numerical overflow.

Developed as the ECE 3301 Midterm 2 project at Cal Poly Pomona.

## Technical Specifications

| Parameter | Specification |
|---|---|
| Microcontroller | PIC18F4321 |
| Programming language | Embedded C |
| Development environment | MPLAB X IDE |
| Compiler | XC8 |
| Oscillator | 1 MHz internal |
| ADC resolution | 10 bits |
| Analog inputs | AN0 and AN1 |
| Input voltage range | 0-5 V |
| Signed operand range | -512 to +511 |
| Operand data type | int16_t |
| Result data type | int32_t |
| Display interface | 8-bit parallel LCD |
| LCD data port | PORTB |
| LCD control pins | RD0-RD2 |
| DIP switches | RD3-RD4 |
| Main loop delay | 150 ms |

## System Architecture

```mermaid
flowchart TD
    A["Potentiometer A"] --> ADC["10-bit ADC"]
    B["Potentiometer B"] --> ADC
    ADC --> CONV["Signed Integer Conversion"]
    CONV --> ALU["32-bit Arithmetic"]
    SW["DIP Switches"] --> ALU
    ALU --> FORMAT["Result Formatting"]
    FORMAT --> LCD["Custom LCD Driver"]
    LCD --> DISP["Character LCD"]
```

## Hardware Configuration

| Connection | PIC18F4321 Pin |
|---|---|
| Potentiometer A | RA0 / AN0 |
| Potentiometer B | RA1 / AN1 |
| LCD data bus | RB0-RB7 |
| LCD Register Select | RD0 |
| LCD Read/Write | RD1 |
| LCD Enable | RD2 |
| DIP switch 1 | RD3 |
| DIP switch 2 | RD4 |

Both potentiometers are connected between +5 V and ground,
with their wiper terminals connected to the analog inputs.

Low-voltage programming is disabled through the configuration
header to allow RB5 to function as a normal I/O pin.

## Operating Modes

| RD4:RD3 | Mode | Operation |
|---|---|---|
| 00 | 0 | Display off |
| 01 | 1 | Addition |
| 10 | 2 | Subtraction |
| 11 | 3 | Multiplication |

The switch configuration is extracted using bit shifting
and masking:

```c
mode = (PORTD >> 3) & 0x03;
```

## Analog-to-Digital Conversion

The ADC converts each potentiometer voltage into an
unsigned 10-bit value ranging from 0 to 1023.

The result is converted into a signed integer by
subtracting 512:

```c
value1 = (int16_t)adcValue1 - 512;
value2 = (int16_t)adcValue2 - 512;
```

| ADC Value | Signed Value |
|---|---|
| 0 | -512 |
| 256 | -256 |
| 512 | 0 |
| 768 | 256 |
| 1023 | +511 |

The ADC reading function selects the requested channel,
allows a 25-microsecond acquisition interval, starts the
conversion, and waits for completion.

The conversion result is assembled from ADRESH and ADRESL.

## Arithmetic Processing

The operands are explicitly promoted to 32-bit signed
integers before performing arithmetic.

```c
result = (int32_t)value1 + (int32_t)value2;

result = (int32_t)value1 - (int32_t)value2;

result = (int32_t)value1 * (int32_t)value2;
```

### Supported Result Ranges

| Operation | Minimum | Maximum |
|---|---:|---:|
| Addition | -1024 | 1022 |
| Subtraction | -1023 | 1023 |
| Multiplication | -261632 | 262144 |

Using 32-bit arithmetic prevents overflow when multiplying
the signed 10-bit input values.

Floating-point operations are not required.

## Custom LCD Driver

Rather than relying on an external LiquidCrystal library,
the retained implementation contains its own LCD control
functions directly within the main C program.

| Function | Purpose |
|---|---|
| LCD_Init | Initialize the display |
| LCD_Command | Send control instructions |
| LCD_Character | Transmit a character |
| LCD_String | Display a string |
| LCD_SetCursor | Set row and column |
| LCD_Clear | Clear the display |
| LCD_ClearLine | Clear an individual row |
| LCD_DisplayOn | Enable the display |
| LCD_DisplayOff | Disable the display |
| ShowValues | Format and display arithmetic results |

The LCD uses an eight-bit parallel data interface with
dedicated RS, RW, and Enable control signals.

## Example LCD Output

For operand A = 125 and operand B = -40:

Addition:

    A:125 B:-40
    ADD:85

Subtraction:

    A:125 B:-40
    SUB:165

Multiplication:

    A:125 B:-40
    MUL:-5000

The display is cleared when switching between active
arithmetic modes.

The main program includes a 150 ms delay between
iterations.

## Functional Verification

| Input A | Input B | Operation | Expected Result |
|---:|---:|---|---:|
| 125 | -40 | Addition | 85 |
| 125 | -40 | Subtraction | 165 |
| 125 | -40 | Multiplication | -5000 |
| -512 | -512 | Multiplication | 262144 |
| -512 | 511 | Multiplication | -261632 |
| 511 | 511 | Addition | 1022 |
| -512 | 511 | Subtraction | -1023 |

These are expected arithmetic results derived from the
retained source code, not newly measured hardware results.

## Source Files

| File | Description |
|---|---|
| [analog_calculator.c](./analog_calculator.c) | ADC, arithmetic, and custom LCD implementation |
| [config.h](./config.h) | PIC18F4321 configuration settings |

Both original files are preserved without functional changes.

The retained implementation is self-contained and does not
require a separate LiquidCrystal source library.

## Build and Run

1. Create a PIC18F4321 project in MPLAB X.
2. Select the XC8 compiler.
3. Import the C source and configuration header.
4. Connect the LCD, potentiometers, and DIP switches.
5. Build the project and program the microcontroller.
6. Adjust the potentiometers and select an arithmetic mode.

## Engineering Skills Demonstrated

- Embedded C programming
- Analog-to-digital conversion
- Analog input interfacing
- Signed integer representation
- 32-bit arithmetic and overflow prevention
- Microcontroller register configuration
- Custom LCD driver development
- Parallel hardware communication
- Bitwise masking and shifting
- Peripheral integration
- Hardware-oriented system design

## Academic Context

- University: Cal Poly Pomona
- Course: ECE 3301
- Assessment: Midterm 2
- Project type: Embedded arithmetic and peripheral integration

Developed according to the original course specifications.

## Navigation

[Return to Embedded Systems Portfolio](../../README.md)
