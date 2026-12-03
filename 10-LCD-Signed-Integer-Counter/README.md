
# Lab 10 | LCD-Based Signed Integer Counter

![Architecture](https://img.shields.io/badge/Architecture-PIC18F4321-blue)
![Language](https://img.shields.io/badge/Language-C-00599C)
![IDE](https://img.shields.io/badge/IDE-MPLAB_X-red)
![Hardware](https://img.shields.io/badge/Hardware-HD44780_LCD-green)
![Interface](https://img.shields.io/badge/Interface-8_bit_Parallel-orange)
![Concept](https://img.shields.io/badge/Concept-Driver_Development-purple)

## Overview

This project implements an interactive signed integer counter using the PIC18F4321 microcontroller and a 16x2 character LCD.

Three active-low pushbuttons allow the user to increment, decrement, and reset the counter. The current signed integer value is displayed on the LCD using a modified LiquidCrystal driver.

The existing LCD driver was extended with a print_int() function that converts signed integers into decimal strings and displays them using the original printing functionality.

The project demonstrates peripheral driver integration, numerical formatting, software debouncing, and modular embedded software development.

Developed as part of ECE 3301L at Cal Poly Pomona.

## Objectives

- Interface an HD44780-compatible LCD with the PIC18F4321.
- Configure an 8-bit parallel LCD data interface.
- Modify an existing peripheral driver.
- Implement a reusable signed integer printing function.
- Convert integers into decimal character strings.
- Interface active-low pushbuttons.
- Implement software debouncing and button-release detection.
- Develop an interactive signed integer counter.
- Separate application logic from peripheral driver functionality.

## Technologies Used

### Software

- MPLAB X IDE
- Microchip XC8 Compiler
- Embedded C
- LiquidCrystal LCD Driver
- C Standard Library
- PIC18F Configuration Registers

### Hardware

- PIC18F4321 microcontroller
- HD44780-compatible 16x2 LCD
- Three pushbuttons
- Pull-up resistors
- PICkit programmer
- Power supply
- Breadboard
- Jumper wires

## System Architecture

The system consists of a user input interface, a signed integer counter application, a reusable LCD driver, and an 8-bit parallel hardware interface.

```mermaid
flowchart TD
    A[Increment Button] --> D[PORTB Inputs]
    B[Decrement Button] --> D
    C[Reset Button] --> D
    D --> E[Button Detection and Debouncing]
    E --> F[Signed Integer Counter]
    F --> G[display_counter]
    G --> H[print_int]
    H --> I[Integer-to-String Conversion]
    I --> J[LiquidCrystal Driver]
    J --> K[PORTA Data Bus]
    J --> L[PORTD Control Signals]
    K --> M[16x2 LCD]
    L --> M
```

## Technical Specifications

| Parameter | Specification |
|---|---|
| Microcontroller | PIC18F4321 |
| Programming language | Embedded C |
| LCD type | HD44780-compatible |
| LCD dimensions | 16 columns x 2 rows |
| LCD data interface | 8-bit parallel |
| Character format | 5x8 dots |
| Counter type | Signed integer |
| Initial counter value | 0 |
| Input method | Three active-low pushbuttons |
| Input monitoring | Polled I/O |
| Debounce delay | 20 ms |
| Internal oscillator | 1 MHz |
| LCD driver | Modified LiquidCrystal |

## GPIO Configuration

### LCD Data Bus

| Microcontroller Pin | LCD Data Pin |
|---|---|
| RA0 | D0 |
| RA1 | D1 |
| RA2 | D2 |
| RA3 | D3 |
| RA4 | D4 |
| RA5 | D5 |
| RA6 | D6 |
| RA7 | D7 |

PORTA is configured as the LCD data output bus.

### LCD Control Signals

| Microcontroller Pin | LCD Signal | Function |
|---|---|---|
| RD0 | RS | Register select |
| RD1 | RW | Read/write control |
| RD2 | E | Enable signal |

The three least significant bits of PORTD control communication with the LCD.

### Pushbutton Inputs

| Microcontroller Pin | Function | Active State |
|---|---|---|
| RB0 | Increment counter | LOW |
| RB1 | Decrement counter | LOW |
| RB2 | Reset counter | LOW |

The pushbuttons utilize pull-up resistors.

- Logic HIGH: Button released
- Logic LOW: Button pressed

## Software Architecture

The implementation is divided into four source and header files.

| File | Responsibility |
|---|---|
| newmain.c | Counter application and pushbutton processing |
| LiquidCrystal.c | LCD driver implementation |
| LiquidCrystal.h | LCD driver declarations and interface |
| config.h | PIC18F4321 configuration settings |

```mermaid
flowchart TD
    A[newmain.c] --> B[LiquidCrystal.h]
    A --> C[config.h]
    B --> D[LiquidCrystal.c]
    D --> E[LCD Commands and Character Data]
    E --> F[Hardware Interface]
```

This organization separates application-level logic from lower-level LCD communication.

## Microcontroller Configuration

### Oscillator Configuration

The application configures the internal oscillator for 1 MHz operation.

```c
#define _XTAL_FREQ 1000000

OSCCONbits.IRCF = 0b100;
```

The frequency definition is used by the XC8 software delay functions.

### Digital I/O Configuration

```c
ADCON1 = 0x0F;
CMCON = 0x07;

TRISA = 0x00;
LATA = 0x00;

TRISD = 0x00;
LATD = 0x00;
```

| Register | Configuration | Purpose |
|---|---|---|
| ADCON1 | 0x0F | Configure analog-capable pins as digital |
| CMCON | 0x07 | Disable comparators |
| TRISA | 0x00 | Configure LCD data bus outputs |
| TRISD | 0x00 | Configure LCD control outputs |
| LATA | 0x00 | Initialize LCD data latch |
| LATD | 0x00 | Initialize LCD control latch |

### Configuration Bits

The original config.h header defines the device configuration.

| Configuration | Setting | Purpose |
|---|---|---|
| OSC | INTIO2 | Internal oscillator with RA6 and RA7 available for port functions |
| WDT | OFF | Disable watchdog timer |
| BOR | OFF | Disable brown-out reset |
| LVP | OFF | Disable low-voltage programming |
| PBADEN | DIG | Configure applicable PORTB pins as digital on reset |
| MCLRE | ON | Enable external reset |
| XINST | OFF | Disable extended instruction set |

## LCD Driver Integration

The application connects the LiquidCrystal driver to the desired microcontroller ports.

```c
pin_setup(&PORTA, &PORTD);

begin(16, 2, LCD_5x8DOTS);
```

The pin_setup() function assigns the data and control ports, while begin() initializes the LCD dimensions, character format, and operating mode.

### Driver Functions

| Function | Purpose |
|---|---|
| pin_setup() | Assign LCD data and control ports |
| begin() | Initialize the LCD |
| clear() | Clear display and return cursor to home |
| print() | Display a character string |
| print_int() | Display a signed integer |
| setCursor() | Set character position |
| write() | Display an individual character |
| sendData() | Transmit character data |
| sendCommand() | Transmit an LCD command |
| pulseEnable() | Generate the LCD enable pulse |
| write8bits() | Transfer an 8-bit value |

## LiquidCrystal Driver Modification

The primary driver modification is the addition of the print_int() function.

### Header Declaration

The function prototype is added to LiquidCrystal.h.

```c
void print_int(int num);
```

This allows application code to call the integer printing function through the existing driver interface.

### Function Implementation

The corresponding function is implemented in LiquidCrystal.c.

```c
void print_int(int num)
{
    char s_num[80];
    sprintf(s_num, "%d", num);

    print(s_num);
}
```

The function performs three operations:

1. Allocates a character buffer.
2. Converts the signed integer into a decimal string using sprintf().
3. Passes the formatted string to the existing print() function.

The %d format specifier supports signed decimal integer representation, including negative values.

### Example Conversions

| Integer Input | Formatted String |
|---|---|
| 0 | "0" |
| 1 | "1" |
| 25 | "25" |
| -1 | "-1" |
| -128 | "-128" |
| 1024 | "1024" |

The implementation extends the original driver without requiring a separate numerical display routine at the application level.

## LCD Communication

The LCD driver uses an 8-bit parallel interface.

The send() function selects whether the transmitted value represents an LCD command or character data.

### Register Select and Read/Write Signals

| RS | RW | Operation |
|---|---|---|
| 0 | 0 | Write LCD command |
| 1 | 0 | Write character data |

The original driver sets RW to zero during transmission.

### Eight-Bit Data Transfer

```c
void write8bits(unsigned char value)
{
    dataPORT->_data = value;

    pulseEnable();
}
```

The driver places the 8-bit value on the assigned data port and generates an enable pulse.

### Enable Pulse

```c
void pulseEnable(void)
{
    signalPORT->_enable = 0;
    __delay_us(1);

    signalPORT->_enable = 1;
    __delay_us(1);

    signalPORT->_enable = 0;
    __delay_us(100);
}
```

The enable pulse allows the LCD controller to receive the transmitted command or character data.

## Signed Integer Counter

The counter is initialized as a signed integer.

```c
int counter = 0;
```

Using a signed integer allows the application to represent positive values, negative values, and zero.

### Pushbutton Definitions

```c
#define INCREMENT_BUTTON PORTBbits.RB0
#define DECREMENT_BUTTON PORTBbits.RB1
#define RESET_BUTTON     PORTBbits.RB2
```

These definitions improve application readability by assigning descriptive names to the physical input pins.

### Counter Operations

| Operation | Implementation |
|---|---|
| Increment | counter++ |
| Decrement | counter-- |
| Reset | counter = 0 |

## Pushbutton Debouncing

Mechanical pushbuttons can produce multiple electrical transitions when pressed or released.

The application implements software debouncing using a 20-millisecond delay followed by a second input-state check.

### Increment Button Implementation

```c
if (INCREMENT_BUTTON == 0)
{
    __delay_ms(20);

    if (INCREMENT_BUTTON == 0)
    {
        counter++;
        display_counter(counter);

        while (INCREMENT_BUTTON == 0);
        __delay_ms(20);
    }
}
```

The decrement and reset buttons use the same general structure.

### Debouncing Sequence

```mermaid
flowchart TD
    A[Check Button] --> B{Button Pressed?}
    B -->|No| A
    B -->|Yes| C[Delay 20 ms]
    C --> D{Still Pressed?}
    D -->|No| A
    D -->|Yes| E[Perform Counter Operation]
    E --> F[Update LCD]
    F --> G{Button Released?}
    G -->|No| G
    G -->|Yes| H[Delay 20 ms]
    H --> A
```

Waiting for the button to be released helps prevent repeated counter operations while a button remains held down.

This implementation uses blocking delays and release-detection loops.

## Display Update Function

The application contains a dedicated function that refreshes the LCD whenever the counter changes.

```c
void display_counter(int counter)
{
    clear();

    print("Counter:");

    setCursor(0, 1);
    print_int(counter);
}
```

The display presents a descriptive label on the first row and the current signed integer value on the second row.

### Initial Display

```text
+----------------+
|Counter:        |
|0               |
+----------------+
```

### Positive Counter Example

```text
+----------------+
|Counter:        |
|12              |
+----------------+
```

### Negative Counter Example

```text
+----------------+
|Counter:        |
|-5              |
+----------------+
```

Clearing the display before updating the counter prevents leftover characters from previous values.

## Main Program Flow

```mermaid
flowchart TD
    A[Start] --> B[Initialize Counter to Zero]
    B --> C[Configure Oscillator]
    C --> D[Configure Digital I/O]
    D --> E[Initialize LCD Driver]
    E --> F[Display Initial Counter]
    F --> G{Increment Button Pressed?}
    G -->|Yes| H[Debounce and Increment]
    H --> I[Update LCD and Wait for Release]
    G -->|No| J{Decrement Button Pressed?}
    I --> J
    J -->|Yes| K[Debounce and Decrement]
    K --> L[Update LCD and Wait for Release]
    J -->|No| M{Reset Button Pressed?}
    L --> M
    M -->|Yes| N[Debounce and Reset]
    N --> O[Update LCD and Wait for Release]
    M -->|No| G
    O --> G
```

## Driver Abstraction

The implementation demonstrates multiple levels of software abstraction.

| Software Layer | Function |
|---|---|
| Application | Manage signed integer counter |
| Formatting | Convert integer into decimal text |
| LCD interface | Display strings and position cursor |
| Communication | Transmit commands and character data |
| Hardware | Control GPIO data and signal pins |

### Function Call Sequence

```mermaid
sequenceDiagram
    participant User
    participant Main as Counter Application
    participant Display as display_counter
    participant Format as print_int
    participant Driver as LiquidCrystal Driver
    participant LCD

    User->>Main: Press pushbutton
    Main->>Main: Debounce and update counter
    Main->>Display: Pass counter value
    Display->>Driver: clear()
    Driver->>LCD: Clear display
    Display->>Driver: print("Counter:")
    Driver->>LCD: Display label
    Display->>Driver: setCursor(0,1)
    Display->>Format: print_int(counter)
    Format->>Format: Convert integer using sprintf
    Format->>Driver: print(formatted string)
    Driver->>LCD: Display counter value
```

This design allows the integer printing functionality to be reused in other LCD-based embedded applications.

## Expected Results

| Test | User Action | Expected Counter |
|---|---|---|
| 1 | Power on | 0 |
| 2 | Press increment | 1 |
| 3 | Press increment again | 2 |
| 4 | Press decrement | 1 |
| 5 | Press decrement again | 0 |
| 6 | Press decrement again | -1 |
| 7 | Press decrement again | -2 |
| 8 | Press reset | 0 |
| 9 | Press and hold increment | 1 |
| 10 | Release and press increment again | 2 |
| 11 | Press reset | 0 |

These results represent the expected behavior based on static analysis of the original implementation.

## Implementation Considerations

- The application utilizes polled I/O rather than interrupts.
- Button debouncing and release detection are blocking operations.
- The counter does not implement explicit overflow protection.
- LCD updates clear and redraw the display.
- Integer formatting uses sprintf() and an 80-byte character buffer.
- The driver uses an 8-bit parallel interface.

These characteristics reflect the original academic implementation and have been preserved without modification.

## Functional Validation

The original laboratory coursework received full academic credit.

Static source code analysis confirms the intended counter operations, signed integer formatting, LCD driver integration, and software debouncing.

Compilation, electrical timing, physical hardware operation, and counter boundary behavior have not been independently reverified for this portfolio.

## Source Code

| File | Description |
|---|---|
| [newmain.c](./newmain.c) | Signed integer counter application |
| [LiquidCrystal.c](./LiquidCrystal.c) | Modified LCD driver implementation |
| [LiquidCrystal.h](./LiquidCrystal.h) | LCD driver declarations |
| [config.h](./config.h) | PIC18F4321 configuration settings |

All original academic source files have been preserved without modifications.

## Build and Run

1. Open MPLAB X IDE.
2. Create a project targeting the PIC18F4321.
3. Select the Microchip XC8 compiler.
4. Add newmain.c and LiquidCrystal.c to the source files.
5. Add LiquidCrystal.h and config.h to the header files.
6. Build the project.
7. Program the microcontroller using a compatible PICkit programmer.
8. Connect the LCD data pins to PORTA.
9. Connect RS, RW, and E to RD0, RD1, and RD2.
10. Connect the three pushbuttons to RB0, RB1, and RB2 using pull-up resistors.
11. Connect the LCD power and contrast circuitry.
12. Verify increment, decrement, reset, and negative number display.

## Engineering Skills Demonstrated

- Embedded C programming
- PIC18F microcontroller architecture
- Peripheral driver integration
- Existing driver extension
- Modular software development
- HD44780 LCD interfacing
- Eight-bit parallel communication
- GPIO configuration
- Register-level programming
- Signed integer manipulation
- Integer-to-string conversion
- Standard library integration
- Software debouncing
- Active-low input processing
- Button-release detection
- Polled I/O
- Human-machine interface development
- Hardware-software integration
- Software abstraction and component reuse

## Original LCD Driver

The LiquidCrystal driver used in this project was originally developed by Anas Salah Eddin and was inspired by Arduino's LiquidCrystal library.

The driver was extended with signed integer printing functionality for this laboratory assignment.

Original driver repository:

[Anas Salah Eddin — ECE 3301 LiquidCrystal Driver](https://github.com/aseddin/ece_3301/tree/main/Module%206%20-%20LCD%20and%20ADC/LCD)

Original author attribution is retained in the source documentation. Redistribution remains subject to the applicable permissions and licensing terms of the original driver.

## Acknowledgments

Developed as part of ECE 3301L laboratory coursework at California State Polytechnic University, Pomona.

Collaborative academic work by David Hernandez and Julia.

## Navigation

[Return to Embedded Systems Portfolio](../README.md)
