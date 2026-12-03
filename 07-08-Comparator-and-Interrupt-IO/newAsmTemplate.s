config OSC = INTIO2
config BOR = OFF
config STVREN = OFF
config WDT = OFF
config MCLRE = ON

#include <xc.inc>

    goto start

psect code

start:

    ; Configure pins as digital.
    setf    ADCON1, a

    ; RB1 input from comparator.
    bsf     TRISB, 1, a

    ; RD1 output to LED.
    bcf     TRISD, 1, a

    ; Start with LED off.
    bcf     LATD, 1, a

infiniteloop:

    ; If RB1 = 1, turn LED on.
    btfsc   PORTB, 1, a
    bsf     LATD, 1, a

    ; If RB1 = 0, turn LED off.
    btfss   PORTB, 1, a
    bcf     LATD, 1, a

    bra     infiniteloop

end


