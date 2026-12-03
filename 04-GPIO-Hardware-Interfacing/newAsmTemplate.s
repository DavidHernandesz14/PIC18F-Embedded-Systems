config OSC = INTIO2
config BOR = OFF        ; Brown-out Reset Enable bits
config STVREN = OFF     ; Stack Full/Underflow Reset Enable bit
config WDT = OFF        ; Watchdog Timer Enable bit
config MCLRE = ON       ; MCLR Pin Enable bit

#include <xc.inc>

    psect code
    goto start

start:
    setf    ADCON1, a       ; Turn off ADC inputs

    movlw   00000010B       ; bit 1 input, bit 0 output
    movwf   TRISC, a        ; RC1 input, RC0 output

    movlw   00000010B       ; bit 1 input, bit 0 output
    movwf   TRISD, a        ; RD1 input, RD0 output

    ; Start LEDs OFF because active LOW means HIGH = OFF
    bsf     LATC, 0, a
    bsf     LATD, 0, a

infloop:
    btfsc   PORTC, 1, a     ; if RC1 = 0, skip next line
    bra     c_high          ; if RC1 = 1, turn LED off

c_low:
    bcf     LATC, 0, a      ; RC1 = 0, RC0 LOW, LED ON
    bra     check_d

c_high:
    bsf     LATC, 0, a      ; RC1 = 1, RC0 HIGH, LED OFF

check_d:
    ; RD0 active LOW LED follows RD1
    btfsc   PORTD, 1, a     
    bra     d_high          

d_low:
    bcf     LATD, 0, a      ; RD1 = 0, RD0 LOW, LED ON
    bra     infloop

d_high:
    bsf     LATD, 0, a      ; RD1 = 1, RD0 HIGH, LED OFF
    bra     infloop

end