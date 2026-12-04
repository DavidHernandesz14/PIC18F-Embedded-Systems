config OSC = INTIO2
config BOR = OFF        ; Brown-out Reset Enable bits
config STVREN = OFF     ; Stack Full/Underflow Reset Enable bit
config WDT = OFF        ; Watchdog Timer Enable bit
config MCLRE = ON       ; MCLR Pin Enable bit

#include <xc.inc>

    goto main
    ; 7-segment display connected to PORTA
    ; segment a to RA6
    ; segment b to RA5
    ; segment c to RA4
    ; segment d to RA3
    ; segment e to RA2
    ; segment f to RA1
    ; segment g to RA0
    ;
    ; DIP switches connected to PORTD
    ; RD0 and RD1
    ;
    ; Common anode display:
    ; 0 = segment ON
    ; 1 = segment OFF

psect code

main:

    ; set the I/O port directions
    setf    ADCON1, a       ; AN inputs are now digital inputs
    clrf    TRISA, a        ; PORTA is output, connected to 7-segment display

    movlw   00000011B
    movwf   TRISD, a        ; RD0 and RD1 are inputs, connected to DIP switches

    ; initial output value
    movlw   01111111B
    movwf   PORTA, a        ; Start with display off

loop:

    ; Read RD0 and RD1 only
    movf    PORTD, w, a
    andlw   00000011B

    ; Check for pattern 0
    xorlw   00000000B
    bz      pattern0

    ; Read switches again
    movf    PORTD, w, a
    andlw   00000011B

    ; Check for pattern 1
    xorlw   00000001B
    bz      pattern1

    ; Read switches again
    movf    PORTD, w, a
    andlw   00000011B

    ; Check for pattern 2
    xorlw   00000010B
    bz      pattern2

    ; If it is not 0, 1, or 2, then it is pattern 3
    goto    pattern3


pattern0:
    movlw   01111111B       ; all segments off
    movwf   PORTA, a
    goto    loop


pattern1:

    movlw   01111110B       ; segment g ON
    movwf   PORTA, a
    call    delay500ms

    movlw   01111111B       ; display off
    movwf   PORTA, a
    call    delay500ms

    goto    loop

pattern2:

    ; a and b ON
    movlw   00011111B
    movwf   PORTA, a
    call    delay500ms

    ; b and c ON
    movlw   01001111B
    movwf   PORTA, a
    call    delay500ms

    ; c and d ON
    movlw   01100111B
    movwf   PORTA, a
    call    delay500ms

    ; d and e ON
    movlw   01110011B
    movwf   PORTA, a
    call    delay500ms

    ; e and f ON
    movlw   01111001B
    movwf   PORTA, a
    call    delay500ms

    ; f and a ON
    movlw   00111101B
    movwf   PORTA, a
    call    delay500ms

    goto    loop

pattern3:

    ; a and f ON
    movlw   00111101B
    movwf   PORTA, a
    call    delay500ms

    ; f and e ON
    movlw   01111001B
    movwf   PORTA, a
    call    delay500ms

    ; e and d ON
    movlw   01110011B
    movwf   PORTA, a
    call    delay500ms

    ; d and c ON
    movlw   01100111B
    movwf   PORTA, a
    call    delay500ms

    ; c and b ON
    movlw   01001111B
    movwf   PORTA, a
    call    delay500ms

    ; b and a ON
    movlw   00011111B
    movwf   PORTA, a
    call    delay500ms

    goto    loop

; SUBROUTINES
delay2550us:                ; 2550 us delay
    movlw   255

l1: decf    WREG, w, a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    bnz l1
    return  1


delay500ms:
    movlw   196
    movwf   0x10, a

l2:
    call    delay2550us
    decf    0x10, f, a
    bnz     l2
    return  1

end