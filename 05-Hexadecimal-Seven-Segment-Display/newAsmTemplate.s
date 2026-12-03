config OSC = INTIO2
config BOR = OFF
config STVREN = OFF
config WDT = OFF
config MCLRE = ON

#include <xc.inc>

    goto start

psect data
lookup:
    DB  0x40, 0x79, 0x24, 0x30
    DB  0x19, 0x12, 0x02, 0x78
    DB  0x00, 0x10, 0x08, 0x03
    DB  0x46, 0x21, 0x06, 0x0E

psect code

SSEG    EQU 0x100
I       EQU 0x70

start:

    ; Move the seven-segment pattern table from program memory
    ; into data memory starting at address 0x100.

    movlw   low lookup
    movwf   TBLPTRL, a

    movlw   high lookup
    movwf   TBLPTRH, a

    movlw   low highword lookup
    movwf   TBLPTRU, a

    lfsr    0, SSEG

    movlw   16
    movwf   I, a

copy_loop:
    TBLRD*+
    movff   TABLAT, POSTINC0
    decf    I, f, a
    bnz     copy_loop

    ; Set the I/O port directions.

    setf    ADCON1, a       ; Turn off ADC, make pins digital

    setf    TRISA, a        ; PORTA input connected to DIP switches
    clrf    TRISB, a        ; PORTB output connected to seven-segment display

    movlw   0x7F
    movwf   LATB, a         ; Turn off display for common anode

infiniteloop:

    movf    PORTA, w, a     ; Read DIP switches from PORTA
    andlw   0x0F            ; Keep only RA0-RA3

    call    hex2sseg, 0

    movwf   LATB, a         ; Output pattern to seven-segment display

    bra     infiniteloop

hex2sseg:

    lfsr    0, SSEG
    movf    PLUSW0, w, a
    return  0

end