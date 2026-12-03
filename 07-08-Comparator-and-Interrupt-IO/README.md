
# Labs 07 & 08 | Analog Comparator and Interrupt-Driven I/O

![Architecture](https://img.shields.io/badge/Architecture-PIC18F4321-blue)
![Language](https://img.shields.io/badge/Language-Assembly-brown)
![Language](https://img.shields.io/badge/Language-C-00599C)
![IDE](https://img.shields.io/badge/IDE-MPLAB_X-red)
![Hardware](https://img.shields.io/badge/Hardware-LM339-green)
![Concept](https://img.shields.io/badge/Concept-Interrupts-purple)

## Overview

This project demonstrates analog and digital hardware interfacing using the PIC18F4321 microcontroller and an external LM339 voltage comparator.

The system compares an adjustable input voltage against a fixed reference voltage and controls an LED according to the comparator output.

Two different software architectures are implemented:

- Lab 07: Polled input/output
- Lab 08: Interrupt-driven input/output

Both approaches are implemented in PIC18F assembly language and embedded C, demonstrating the differences between continuous polling and event-driven embedded systems programming.

Developed as part of ECE 3301L at Cal Poly Pomona.

## Objectives

- Interface an external analog comparator with a microcontroller.
- Implement voltage threshold detection.
- Configure digital input and output pins.
- Implement continuous polling in Assembly and C.
- Configure external hardware interrupts.
- Develop interrupt service routines.
- Implement dynamic rising-edge and falling-edge selection.
- Compare polling and interrupt-driven software architectures.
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
- LM339 analog comparator
- PICkit programmer
- 10 kΩ potentiometer
- 1 kΩ resistors
- 330 Ω current-limiting resistor
- LED
- 5 V power supply
- Breadboard
- Jumper wires

## System Architecture

Both laboratories utilize the same hardware configuration. The LM339 comparator converts the relationship between two analog voltages into a digital signal that is processed by the PIC18F4321.

```mermaid
flowchart LR
    A[5 V Supply] --> B[Voltage Divider]
    A --> C[Potentiometer]
    B --> D[2.5 V Reference]
    C --> E[Adjustable Voltage]
    D --> F[LM339 Comparator]
    E --> F
    F --> G[RB1 / INT1]
    G --> H[PIC18F4321]
    H --> I[RD1 Output]
    I --> J[LED]
```

## Hardware Configuration

| Component | Specification | Function |
|---|---|---|
| Microcontroller | PIC18F4321 | Digital processing and hardware control |
| Comparator | LM339 | Analog voltage comparison |
| Voltage divider | Two 1 kΩ resistors | Generate reference voltage |
| Potentiometer | 10 kΩ | Generate adjustable input voltage |
| Pull-up resistor | 1 kΩ | Establish comparator HIGH output |
| LED resistor | 330 Ω | Limit LED current |
| Power supply | 5 V | Provide circuit power |

## GPIO Configuration

| Component | MCU Pin | Direction | Function |
|---|---|---|---|
| Comparator output | RB1 / INT1 | Input | Read voltage comparison result |
| LED | RD1 | Output | Indicate comparator state |

The LED operates in an active-high configuration.

- Logic HIGH: LED ON
- Logic LOW: LED OFF

## Voltage Comparison

The fixed reference voltage is generated using two equivalent resistors connected as a voltage divider.

```math
V_y = V_{CC}\frac{R_2}{R_1+R_2}
```

Using a 5 V supply and two 1 kΩ resistors:

```math
V_y = 5\frac{1000}{1000+1000}=2.5V
```

The potentiometer provides an adjustable input voltage Vx.

The comparator produces a digital output based on the relationship between the adjustable input voltage and the reference voltage.

| Voltage Condition | Comparator Output | LED State |
|---|---|---|
| Vx > Vy | HIGH | ON |
| Vx < Vy | LOW | OFF |
| Vx = Vy | Not specified | Not specified |

This represents the intended comparator behavior. Actual operation depends on the comparator's input common-mode range, offset voltage, and electrical characteristics.

# Lab 07 | Polled I/O

## Overview

The polling implementation continuously monitors the comparator output through RB1 and updates the LED through RD1.

The microcontroller repeatedly checks the input state during every iteration of the main program loop.

## Program Flow

```mermaid
flowchart TD
    A[Start] --> B[Configure Digital I/O]
    B --> C[Initialize LED OFF]
    C --> D[Read RB1]
    D --> E{Input HIGH?}
    E -->|Yes| F[Turn LED ON]
    E -->|No| G[Turn LED OFF]
    F --> D
    G --> D
```

## Assembly Implementation

The assembly implementation utilizes individual bit-test instructions to determine the comparator output state.

```asm
infiniteloop:

    btfsc   PORTB, 1, a
    bsf     LATD, 1, a

    btfss   PORTB, 1, a
    bcf     LATD, 1, a

    bra     infiniteloop
```

The program continuously checks RB1 and modifies the corresponding LED output latch.

### Assembly Instructions

| Instruction | Purpose |
|---|---|
| SETF | Set register bits |
| BSF | Set an individual register bit |
| BCF | Clear an individual register bit |
| BTFSC | Test a bit and skip if clear |
| BTFSS | Test a bit and skip if set |
| BRA | Implement continuous execution |

## C Implementation

The embedded C implementation utilizes a conditional statement within an infinite loop.

```c
while(1)
{
    if(PORTBbits.RB1 == 1)
    {
        LATDbits.LATD1 = 1;
    }
    else
    {
        LATDbits.LATD1 = 0;
    }
}
```

The program continuously evaluates the comparator output and updates the LED accordingly.

## Polling Characteristics

- Continuous input monitoring
- Simple control flow
- Direct register-level hardware interaction
- No external interrupt configuration
- Repeated CPU execution regardless of input changes

# Lab 08 | Interrupt-Driven I/O

## Overview

The interrupt-driven implementation performs the same hardware functionality without continuously polling the comparator output.

The main program initializes the digital I/O and external interrupt configuration. After initialization, the processor remains in an idle software loop.

Changes in the comparator output trigger the INT1 interrupt, allowing an interrupt service routine to update the LED.

## Program Flow

```mermaid
flowchart TD
    A[Start] --> B[Configure Digital I/O]
    B --> C[Initialize LED and Interrupt Edge]
    C --> D[Clear INT1 Flag]
    D --> E[Enable INT1]
    E --> F[Enable Global Interrupts]
    F --> G[Idle Main Loop]
    G -->|INT1 Event| H[Interrupt Service Routine]
    H --> I[Read Comparator State]
    I --> J[Update LED]
    J --> K[Configure Next Interrupt Edge]
    K --> L[Clear Interrupt Flag]
    L --> M[Return from Interrupt]
    M --> G
```

## Interrupt Configuration

| Register or Bit | Function |
|---|---|
| ADCON1 | Configure analog-capable pins for digital operation |
| TRISB1 | Configure RB1 as input |
| TRISD1 | Configure RD1 as output |
| INTCON3.INT1IF | External interrupt status flag |
| INTCON3.INT1IE | Enable INT1 interrupt |
| INTCON2.INTEDG1 | Select interrupt trigger edge |
| INTCON.GIE | Enable global interrupts |
| LATD1 | Control LED output |

## Dynamic Interrupt Edge Selection

The PIC18F external interrupt configuration allows selection of either a rising or falling edge.

To respond to both comparator transitions, the interrupt service routine changes the configured edge according to the current input state.

| Current RB1 State | LED State | INTEDG1 | Next Expected Transition |
|---|---|---|---|
| HIGH | ON | 0 | Falling edge |
| LOW | OFF | 1 | Rising edge |

```mermaid
stateDiagram-v2
    [*] --> LED_OFF
    LED_OFF --> LED_ON: Rising Edge
    LED_ON --> LED_OFF: Falling Edge
```

The diagram illustrates the intended state transitions during normal operation.

## Assembly Implementation

The assembly implementation defines separate reset and interrupt vector sections.

```asm
psect resetVec,class=CODE,reloc=2
resetVec:
    goto start

psect intVec,class=CODE,reloc=2
intVec:
    goto interrupt
```

The main program configures the GPIO pins, initializes the LED to OFF, selects the rising edge, clears the interrupt flag, and enables external and global interrupts.

### Idle Main Loop

```asm
infiniteloop:
    bra     infiniteloop
```

No input polling or LED control is performed within the main loop.

### Interrupt Service Routine

```asm
interrupt:

    btfsc   PORTB, 1, a
    bsf     LATD, 1, a

    btfss   PORTB, 1, a
    bcf     LATD, 1, a

    btfsc   PORTB, 1, a
    bcf     INTCON2, 5, a

    btfss   PORTB, 1, a
    bsf     INTCON2, 5, a

    bcf     INTCON3, 0, a

    retfie
```

The interrupt service routine updates the LED, configures the next interrupt edge, clears the interrupt flag, and returns control to the main program.

### Assembly Instructions

| Instruction | Purpose |
|---|---|
| GOTO | Transfer control to a program location |
| BSF | Enable register bits or set output states |
| BCF | Clear register bits or interrupt flags |
| BTFSC | Test a bit and skip if clear |
| BTFSS | Test a bit and skip if set |
| BRA | Maintain the idle main loop |
| RETFIE | Return from an interrupt |

## C Implementation

The embedded C implementation utilizes a dedicated interrupt service routine.

```c
void __interrupt() ISR(void)
{
    if (INTCON3bits.INT1IF == 1)
    {
        LATDbits.LATD1 = PORTBbits.RB1;

        if (PORTBbits.RB1 == 1)
        {
            INTCON2bits.INTEDG1 = 0;
        }
        else
        {
            INTCON2bits.INTEDG1 = 1;
        }

        INTCON3bits.INT1IF = 0;
    }
}
```

The interrupt service routine checks the INT1 interrupt flag before processing the comparator state.

The LED is updated, and the interrupt edge is configured to detect the next opposite transition.

### Main Program

The main program performs the following operations:

1. Configures digital I/O.
2. Configures RB1 as the comparator input.
3. Configures RD1 as the LED output.
4. Initializes the LED according to the current comparator state.
5. Configures the next interrupt edge.
6. Clears the external interrupt flag.
7. Enables INT1 and global interrupts.
8. Enters an empty infinite loop.

```c
while(1)
{

}
```

All subsequent LED control is performed through the interrupt service routine.

## Assembly vs. C Interrupt Implementation

| Characteristic | Assembly | C |
|---|---|---|
| Interrupt vector | Explicit vector section | Compiler-managed |
| Register access | Direct bit instructions | Register bit fields |
| Initial LED state | OFF | Matches comparator state |
| Initial interrupt edge | Rising edge | Based on comparator state |
| Dynamic edge selection | Supported | Supported |
| Interrupt flag handling | Direct register operation | Named register bit |
| Main loop | Idle branch | Empty while loop |
| Interrupt return | RETFIE | Compiler-managed |

The original Assembly implementation initially waits for a rising edge, while the C implementation synchronizes its initial state with the comparator input.

# Polling vs. Interrupt-Driven I/O

## Architectural Comparison

| Characteristic | Lab 07: Polling | Lab 08: Interrupts |
|---|---|---|
| Input monitoring | Continuous | Event-driven |
| LED control | Main program | Interrupt service routine |
| CPU involvement | Repeated input checks | Interrupt-triggered processing |
| Interrupt configuration | Not required | Required |
| Main loop | Active polling | Idle |
| Implementation complexity | Lower | Higher |
| Additional processing potential | Limited by polling workload | Main program available for other tasks |
| Hardware functionality | Comparator-controlled LED | Comparator-controlled LED |

The interrupt-driven architecture eliminates the need for continuous input polling and demonstrates a programming model suitable for more complex embedded systems.

The idle loops used in this project do not place the processor into a hardware low-power sleep mode.

## Expected Results

| Adjustable Voltage | Reference Voltage | Comparator Output | Expected LED State |
|---|---|---|---|
| 1.0 V | 2.5 V | LOW | OFF |
| 2.0 V | 2.5 V | LOW | OFF |
| 3.0 V | 2.5 V | HIGH | ON |

### Interrupt Transition Tests

| Transition | Expected LED State | Next Interrupt Edge |
|---|---|---|
| LOW to HIGH | ON | Falling |
| HIGH to LOW | OFF | Rising |

Both polling and interrupt-driven implementations are designed to produce equivalent steady-state hardware functionality.

## Functional Validation

The combined laboratory assignment received full academic credit (20/20).

Source code analysis confirms the intended polling logic, external interrupt configuration, LED control, and dynamic edge selection.

Compilation, interrupt vector placement, electrical characteristics, and physical hardware operation have not been independently reverified for this portfolio.

## Source Code

### Lab 07 — Polled I/O

| File | Description |
|---|---|
| [Lab_7_newAsmTemplate.s](./Lab_7_newAsmTemplate.s) | Assembly polling implementation |
| [Lab_7_newmain.c](./Lab_7_newmain.c) | Embedded C polling implementation |

### Lab 08 — Interrupt-Driven I/O

| File | Description |
|---|---|
| [Lab_8_newAsmTemplate.s](./Lab_8_newAsmTemplate.s) | Assembly interrupt implementation |
| [Lab_8_newmain.c](./Lab_8_newmain.c) | Embedded C interrupt implementation |

The original academic source code has been preserved without modifications.

## Build and Run

1. Open MPLAB X IDE.
2. Create a project targeting the PIC18F4321.
3. Select the desired polling or interrupt implementation.
4. Add the corresponding Assembly or C source file.
5. Configure the appropriate compiler and device settings.
6. Build the project.
7. Program the microcontroller using a compatible PICkit programmer.
8. Assemble the comparator and LED circuit.
9. Connect the LM339 output to RB1.
10. Connect the LED circuit to RD1.
11. Adjust the potentiometer within the comparator's valid operating range.
12. Observe the LED response as the input crosses the reference voltage.

Each implementation should be built as a separate project.

The C implementations require the original config.h configuration header if it is not included in the repository.

The Assembly interrupt implementation also requires correct reset and interrupt vector placement through the project linker configuration.

## Engineering Skills Demonstrated

- Embedded systems programming
- PIC18F microcontroller architecture
- Embedded C programming
- Assembly language programming
- Analog comparator interfacing
- Voltage divider circuits
- Digital GPIO configuration
- Continuous polling
- External hardware interrupts
- Interrupt service routines
- Rising-edge and falling-edge detection
- Interrupt flag management
- Event-driven programming
- Register-level programming
- Hardware-software integration
- Comparative software architecture analysis

## Acknowledgments

Developed as part of ECE 3301L laboratory coursework at California State Polytechnic University, Pomona.

Collaborative academic work by David Hernandez and Julia.

## Navigation

[Return to Embedded Systems Portfolio](../README.md)
