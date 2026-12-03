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

SSEG        EQU 0x100
I           EQU 0x70
NUMBER1     EQU 0x71
NUMBER2     EQU 0x72

start:

    ; Copy seven-segment lookup table into data memory.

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
    decfsz  I, f, a
    bra     copy_loop

    ; Configure ports.

    setf    ADCON1, a       ; Make pins digital
    setf    TRISD, a        ; PORTD input for DIP switches
    clrf    TRISA, a        ; PORTA output for seven-segment display

    movlw   0x7F
    movwf   LATA, a         ; Display off for common anode

infiniteloop:

    ; First number from RD0-RD2.

    movf    PORTD, w, a
    andlw   0x07
    movwf   NUMBER1, a

    ; Second number from RD4-RD6.

    movf    PORTD, w, a
    andlw   0x70
    movwf   NUMBER2, a

    swapf   NUMBER2, w, a
    andlw   0x07
    movwf   NUMBER2, a

    ; Add both numbers. Result stays in W.

    movf    NUMBER1, w, a
    addwf   NUMBER2, w, a

    ; Convert sum to seven-segment pattern.

    call    hex2sseg, 0
    movwf   LATA, a

    bra     infiniteloop

hex2sseg:

    lfsr    0, SSEG
    movf    PLUSW0, w, a
    return  0

end


