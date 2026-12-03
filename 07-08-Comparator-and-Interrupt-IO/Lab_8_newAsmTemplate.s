config OSC = INTIO2
config BOR = OFF
config STVREN = OFF
config WDT = OFF
config MCLRE = ON

#include <xc.inc>

psect resetVec,class=CODE,reloc=2
resetVec:
    goto start

psect intVec,class=CODE,reloc=2
intVec:
    goto interrupt

psect code

start:

    setf    ADCON1, a

    bsf     TRISB, 1, a
    bcf     TRISD, 1, a

    bcf     LATD, 1, a

    ; Rising edge first
    bsf     INTCON2, 5, a

    ; Clear INT1 flag
    bcf     INTCON3, 0, a

    ; Enable INT1
    bsf     INTCON3, 3, a

    ; Enable global interrupts
    bsf     INTCON, 7, a

infiniteloop:
    bra     infiniteloop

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

end

