
# Lab 09 | ADC-Based Digital Voltmeter

![Architecture](https://img.shields.io/badge/Architecture-PIC18F4321-blue)
![Language](https://img.shields.io/badge/Language-C-00599C)
![IDE](https://img.shields.io/badge/IDE-MPLAB_X-red)
![ADC](https://img.shields.io/badge/ADC-10_bit-orange)
![Hardware](https://img.shields.io/badge/Hardware-7447_Decoders-green)
![Measurement](https://img.shields.io/badge/Measurement-0--5V-purple)

## Overview

This project implements a digital voltmeter using the PIC18F4321 microcontroller's integrated 10-bit analog-to-digital converter (ADC).

An adjustable analog voltage is supplied through a potentiometer connected to AN0. The microcontroller converts the analog signal into a digital value, calculates the corresponding voltage, and displays the result using two seven-segment display digits.

The measured voltage is rounded to the nearest tenth of a volt using integer arithmetic and transmitted through PORTB as two packed binary-coded decimal (BCD) digits.

Two external 7447 decoder ICs convert the BCD values into seven-segment display signals.

Developed as part of ECE 3301L at Cal Poly Pomona.

## Objectives

- Configure the PIC18F4321 integrated ADC module.
- Acquire analog voltage measurements through AN0.
- Convert 10-bit ADC readings into voltage values.
- Implement integer-based voltage scaling and rounding.
- Extract whole and fractional decimal digits.
- Implement packed BCD encoding.
- Interface external BCD-to-seven-segment decoders.
- Configure microcontroller oscillator and programming settings.
- Develop practical analog and digital hardware integration skills.

## Technologies Used

### Software

- MPLAB X IDE
- Microchip XC8 Compiler
- Embedded C
- PIC18F Configuration Registers
- Standard Integer Types

### Hardware

- PIC18F4321 microcontroller
- PICkit programmer
- Two 7447 BCD-to-seven-segment decoders
- Two common-anode seven-segment display digits
- Potentiometer
- Current-limiting resistors
- 5 V power supply
- Breadboard
- Jumper wires

## System Architecture

The digital voltmeter consists of an analog input stage, an ADC processing stage, a numerical conversion stage, and an external display decoding stage.

```mermaid
flowchart TD
    A[5 V Supply] --> B[Potentiometer]
    B --> C[AN0 Analog Input]
    C --> D[10-bit ADC]
    D --> E[Voltage Scaling and Rounding]
    E --> F[Decimal Digit Extraction]
    F --> G[Packed BCD Output]
    G --> H[PORTB Upper Nibble]
    G --> I[PORTB Lower Nibble]
    H --> J[7447 Decoder]
    I --> K[7447 Decoder]
    J --> L[Whole Voltage Digit]
    K --> M[Fractional Voltage Digit]
```

## Technical Specifications

| Parameter | Specification |
|---|---|
| Microcontroller | PIC18F4321 |
| Programming language | Embedded C |
| ADC resolution | 10-bit |
| ADC digital range | 0-1023 |
| Analog voltage range | 0-5 V |
| Analog input channel | AN0 |
| Display resolution | 0.1 V |
| Display range | 0.0-5.0 V |
| Output encoding | Packed BCD |
| Output port | PORTB |
| Internal oscillator | 1 MHz |
| Programmed loop delay | 100 ms |
| ADC acquisition delay | 25 us |
| ADC monitoring method | Polled conversion completion |

## Hardware Configuration

| Component | Connection | Function |
|---|---|---|
| Potentiometer terminal 1 | +5 V | Upper voltage reference |
| Potentiometer terminal 2 | Ground | Lower voltage reference |
| Potentiometer wiper | RA0 / AN0 | Adjustable analog voltage |
| First 7447 decoder | RB4-RB7 | Whole voltage digit |
| Second 7447 decoder | RB0-RB3 | Fractional voltage digit |
| Seven-segment displays | 7447 outputs | Display measured voltage |

The potentiometer operates as an adjustable voltage divider, allowing the input voltage to be varied between ground and the supply voltage.

## Analog-to-Digital Conversion

The PIC18F4321 contains a 10-bit ADC that converts an analog input voltage into a digital representation.

The ADC provides 1024 possible digital codes, ranging from 0 to 1023.

```math
2^{10}=1024
```

The nominal ADC quantization step for a 5 V reference is approximately:

```math
\Delta V=\frac{5}{1024}\approx4.88\text{ mV}
```

The voltage reconstruction algorithm used in this implementation scales the ADC reading according to:

```math
V=\frac{ADC}{1023}\times5
```

Although the ADC provides a finer measurement resolution, the display presents the voltage to one decimal place.

## ADC Configuration

The ADC module is initialized through a dedicated function.

```c
void ADC_Init(void)
{
    ADCON1 = 0x0E;

    ADCON2 = 0x81;

    ADCON0 = 0x01;
}
```

### ADC Register Configuration

| Register | Value | Purpose |
|---|---|---|
| ADCON0 | 0x01 | Select AN0 and enable ADC module |
| ADCON1 | 0x0E | Configure AN0 as analog input |
| ADCON2 | 0x81 | Configure conversion clock and right-justified result |
| ADRESH | Dynamic | Upper ADC result bits |
| ADRESL | Dynamic | Lower ADC result bits |
| GO | Dynamic | Start conversion and monitor completion |

## ADC Acquisition

The ADC_Read function performs analog signal acquisition and retrieves the resulting 10-bit digital value.

```c
uint16_t ADC_Read(void)
{
    __delay_us(25);

    ADCON0bits.GO = 1;

    while (ADCON0bits.GO == 1)
    {
    }

    return ((uint16_t)ADRESH << 8) | ADRESL;
}
```

The function performs the following operations:

1. Allows a 25-microsecond acquisition period.
2. Starts analog-to-digital conversion.
3. Waits for the conversion to complete.
4. Combines the upper and lower ADC result registers.
5. Returns the digital ADC measurement.

### ADC Result Reconstruction

The right-justified ADC result is reconstructed by shifting ADRESH and combining it with ADRESL.

```c
((uint16_t)ADRESH << 8) | ADRESL
```

This reconstructs the complete 10-bit measurement within a 16-bit unsigned integer.

## Integer-Based Voltage Conversion

The digital ADC reading is converted into tenths of a volt using integer arithmetic.

```c
voltageTenths =
    (uint8_t)(((uint32_t)adcValue * 50UL + 511UL) / 1023UL);
```

The calculation is equivalent to:

```math
V_{tenths}=
\left\lfloor
\frac{50(ADC)+511}{1023}
\right\rfloor
```

Multiplication by 50 converts the full-scale ADC measurement into a range of 0 to 50 tenths of a volt.

Adding 511 before integer division provides rounding to the nearest tenth rather than simple truncation.

The use of a 32-bit intermediate value supports safe numerical scaling without overflowing the intermediate calculation.

### Example Calculation

For an ADC reading of 512:

```math
V_{tenths}=
\left\lfloor
\frac{512(50)+511}{1023}
\right\rfloor=25
```

Therefore:

```math
V=2.5\text{ V}
```

### Advantages of Integer Arithmetic

- Avoids floating-point calculations.
- Reduces numerical processing overhead.
- Provides consistent display rounding.
- Simplifies decimal digit extraction.
- Demonstrates resource-conscious embedded programming.

## Decimal Digit Extraction

After voltage conversion, the whole and fractional digits are extracted using integer division and the modulo operator.

```c
wholeDigit = voltageTenths / 10;
fractionalDigit = voltageTenths % 10;
```

For a calculated voltage of 3.7 V:

```text
voltageTenths   = 37
wholeDigit      = 3
fractionalDigit = 7
```

Each decimal digit is represented using four BCD bits.

## Packed BCD Encoding

The two decimal digits are combined into a single 8-bit output value.

```c
LATB = (uint8_t)((wholeDigit << 4) | fractionalDigit);
```

The whole digit is shifted into the upper nibble, while the fractional digit occupies the lower nibble.

### PORTB Bit Mapping

```text
PORTB Register

Bit:    7   6   5   4   3   2   1   0
      +---+---+---+---+---+---+---+---+
      | W3| W2| W1| W0| F3| F2| F1| F0|
      +---+---+---+---+---+---+---+---+
          Whole Digit    Fractional Digit
```

### Example: 3.7 V

```text
Whole digit:       0011
Fractional digit:  0111

Packed BCD:        0011 0111
Hexadecimal:       0x37
Displayed voltage: 3.7 V
```

## External Display Decoding

The project utilizes two 7447 BCD-to-seven-segment decoder ICs.

Each decoder receives one four-bit BCD digit and generates the corresponding active-low segment control signals for a common-anode seven-segment display.

```mermaid
flowchart LR
    A[PORTB] --> B[RB7-RB4]
    A --> C[RB3-RB0]
    B --> D[7447 Decoder 1]
    C --> E[7447 Decoder 2]
    D --> F[Whole Digit Display]
    E --> G[Fractional Digit Display]
```

Using external decoders eliminates the need for software-based seven-segment lookup tables and allows the microcontroller to output the decimal digits directly in BCD format.

## Microcontroller Configuration

The original config.h file contains the PIC18F4321 configuration settings.

### Key Configuration Bits

| Configuration | Setting | Purpose |
|---|---|---|
| OSC | INTIO2 | Internal oscillator operation |
| LVP | OFF | Enable normal RB5 digital I/O |
| PBADEN | DIG | Configure PORTB analog-capable pins as digital on reset |
| WDT | OFF | Disable watchdog timer |
| BOR | OFF | Disable brown-out reset |
| MCLRE | ON | Enable external master reset |
| XINST | OFF | Disable extended instruction set |

### Low-Voltage Programming

The low-voltage programming configuration is explicitly disabled.

```c
#pragma config LVP = OFF
```

This allows RB5 to operate as a normal digital I/O pin.

Since the packed BCD output requires all eight PORTB pins, disabling low-voltage programming is an important hardware configuration requirement.

## Oscillator Configuration

The program configures the internal oscillator for 1 MHz operation.

```c
#define _XTAL_FREQ 1000000UL

OSCCONbits.IRCF = 0b100;
OSCCONbits.SCS = 0b10;
```

The oscillator frequency definition is used by the XC8 software delay functions.

## GPIO Configuration

```c
TRISAbits.TRISA0 = 1;

TRISB = 0x00;
LATB = 0x00;
```

| Register | Configuration | Purpose |
|---|---|---|
| TRISA0 | 1 | Configure AN0 as input |
| TRISB | 0x00 | Configure all PORTB pins as outputs |
| LATB | Initially 0x00 | Initialize BCD output |

## Main Program Loop

The main program repeatedly samples the analog voltage, performs numerical conversion, extracts both decimal digits, and updates PORTB.

```c
while (1)
{
    adcValue = ADC_Read();

    voltageTenths =
        (uint8_t)(((uint32_t)adcValue * 50UL + 511UL) / 1023UL);

    wholeDigit = voltageTenths / 10;
    fractionalDigit = voltageTenths % 10;

    LATB = (uint8_t)((wholeDigit << 4) | fractionalDigit);

    __delay_ms(100);
}
```

The programmed 100-millisecond delay provides an approximate display update rate of 10 Hz, excluding ADC conversion and processing time.

## Program Flow

```mermaid
flowchart TD
    A[Start] --> B[Configure Internal Oscillator]
    B --> C[Configure GPIO]
    C --> D[Initialize ADC]
    D --> E[Acquisition Delay]
    E --> F[Start ADC Conversion]
    F --> G{Conversion Complete?}
    G -->|No| G
    G -->|Yes| H[Read ADC Result]
    H --> I[Scale and Round Voltage]
    I --> J[Extract Decimal Digits]
    J --> K[Pack BCD Digits]
    K --> L[Write to LATB]
    L --> M[Delay 100 ms]
    M --> E
```

## Software Architecture

| Function | Responsibility |
|---|---|
| main() | Configure hardware and execute continuous measurement loop |
| ADC_Init() | Initialize ADC configuration registers |
| ADC_Read() | Acquire and return a digital voltage measurement |
| config.h | Define microcontroller configuration bits |

Separating ADC initialization and acquisition into dedicated functions improves source code organization and readability.

## Expected Results

The following values represent calculated outputs based on the original voltage conversion algorithm.

| ADC Reading | Approximate Input Voltage | Display | PORTB Output |
|---|---|---|---|
| 0 | 0.000 V | 0.0 | 0x00 |
| 205 | 1.002 V | 1.0 | 0x10 |
| 307 | 1.500 V | 1.5 | 0x15 |
| 409 | 1.999 V | 2.0 | 0x20 |
| 512 | 2.502 V | 2.5 | 0x25 |
| 614 | 3.001 V | 3.0 | 0x30 |
| 675 | 3.299 V | 3.3 | 0x33 |
| 819 | 4.003 V | 4.0 | 0x40 |
| 921 | 4.501 V | 4.5 | 0x45 |
| 1023 | 5.000 V | 5.0 | 0x50 |

The system is designed to display the measured voltage throughout the intended 0-5 V input range.

## Functional Validation

The original laboratory coursework received full academic credit.

Static source code analysis confirms the intended ADC acquisition, voltage scaling, rounding, decimal digit extraction, and packed BCD output functionality.

The original implementation uses polled ADC conversion completion rather than interrupt-driven conversion handling.

Compilation, physical voltage accuracy, ADC timing compliance, and hardware functionality have not been independently reverified for this portfolio.

## Source Code

| File | Description |
|---|---|
| [newmain.c](./newmain.c) | Digital voltmeter implementation |
| [config.h](./config.h) | PIC18F4321 configuration settings |

Both original academic source files are preserved without modifications.

## Build and Run

1. Open MPLAB X IDE.
2. Create a project targeting the PIC18F4321.
3. Select the Microchip XC8 compiler.
4. Add newmain.c to the project source files.
5. Add config.h to the project header files.
6. Build the project.
7. Program the microcontroller using a compatible PICkit programmer.
8. Connect the potentiometer wiper to AN0.
9. Connect PORTB to the two 7447 decoder ICs.
10. Connect the decoder outputs to the common-anode seven-segment displays using appropriate current-limiting resistors.
11. Adjust the potentiometer and observe the displayed voltage.

## Engineering Skills Demonstrated

- Embedded C programming
- PIC18F microcontroller architecture
- Analog-to-digital conversion
- Analog voltage acquisition
- ADC register configuration
- ADC result reconstruction
- Integer-based numerical scaling
- Numerical rounding
- Bitwise operations
- Packed BCD encoding
- Decimal digit extraction
- External hardware decoder interfacing
- Seven-segment display control
- Oscillator configuration
- Microcontroller configuration bits
- Modular software development
- Hardware-software integration

## Acknowledgments

Developed as part of ECE 3301L laboratory coursework at California State Polytechnic University, Pomona.

Collaborative academic work by David Hernandez and Julia.

## Navigation

[Return to Embedded Systems Portfolio](../README.md)
