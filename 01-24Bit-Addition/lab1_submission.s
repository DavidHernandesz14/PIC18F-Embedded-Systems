#include <xc.inc>
    ;psect code
    
    num_AH equ 0x20
    num_AM equ 0x21
    num_AL equ 0x22
 
    num_BL equ 0x50
    num_BM equ 0x51
    num_BH equ 0x52
 
    ; A = 0xF191B5
    movlw 0xB5
    movwf num_AL, f, a
    movlw 0x91
    movwf num_AM, f, a
    movlw 0xF1
    movwf num_AH, f, a
    
    ; B = 0x07A204
    movlw 0x04
    movwf num_BL, f, a
    movlw 0xA2
    movwf num_BM, f, a
    movlw 0x07
    movwf num_BH, f, a
    
    clrf WREG
    
    ; sum low bytes
    movf num_AL, w, a
    addwf num_BL, w, a
    movwf num_BL, f, a
    
    ;sum middle bytes
    movf num_AM, w, a
    addwfc num_BM, w, a
    movwf num_BM, f, a
    
    ;sum high bytes
    movf num_AH, w, a
    addwfc num_BH, w, a
    movwf num_BH, f, a
   
end



