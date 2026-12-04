/* 
 * File:   newmain.c
 * Author: david
 *
 * Created on July 9, 2026, 4:27 PM
 */

#include <stdio.h>
#include <stdlib.h>
#include "config.h"
#include <stdint.h>

/*
 * 7-segment display connected to PORTA
 * segment a -> RA6
 * segment b -> RA5
 * segment c -> RA4
 * segment d -> RA3
 * segment e -> RA2
 * segment f -> RA1
 * segment g -> RA0
 *
 * DIP switches connected to PORTD
 * RD0 and RD1
 *
 * Pattern:
 * 0: Display is off
 * 1: Display toggles the negative sign, segment g
 * 2: Rotate 2 perimeter segments clockwise
 * 3: Rotate 2 perimeter segments counterclockwise
 *
 * Common anode display:
 * 0 = segment ON
 * 1 = segment OFF
 */

#define _XTAL_FREQ 1000000

#define SWITCHES  (PORTD & 0x03)

int main() 
{
    // All AN inputs are digital
    ADCON1 = 0x0f;
    
    // PORTA is output, connected to 7-segment display
    TRISA = 0x00;
    
    // RD0 and RD1 are inputs, connected to DIP switches
    TRISD = 0x03;
    
    // Initialize display to off
    PORTA = 0x7F;
    
    while (1)
    {
        // Pattern 0: Display is off
        if (SWITCHES == 0)
        {
            PORTA = 0x7F;
        }
        
        // Pattern 1: Toggle negative sign, segment g
        else if (SWITCHES == 1)
        {
            PORTA = 0b01111110;     // segment g ON
            __delay_ms(500);
            
            PORTA = 0b01111111;     // display OFF
            __delay_ms(500);
        }
        
        // Pattern 2: Rotate 2 perimeter segments clockwise
        else if (SWITCHES == 2)
        {
            // a and b ON
            PORTA = 0b00011111;
            __delay_ms(500);
            
            // b and c ON
            PORTA = 0b01001111;
            __delay_ms(500);
            
            // c and d ON
            PORTA = 0b01100111;
            __delay_ms(500);
            
            // d and e ON
            PORTA = 0b01110011;
            __delay_ms(500);
            
            // e and f ON
            PORTA = 0b01111001;
            __delay_ms(500);
            
            // f and a ON
            PORTA = 0b00111101;
            __delay_ms(500);
        }
        
        // Pattern 3: Rotate 2 perimeter segments counterclockwise
        else if (SWITCHES == 3)
        {
            // a and f ON
            PORTA = 0b00111101;
            __delay_ms(500);
            
            // f and e ON
            PORTA = 0b01111001;
            __delay_ms(500);
            
            // e and d ON
            PORTA = 0b01110011;
            __delay_ms(500);
            
            // d and c ON
            PORTA = 0b01100111;
            __delay_ms(500);
            
            // c and b ON
            PORTA = 0b01001111;
            __delay_ms(500);
            
            // b and a ON
            PORTA = 0b00011111;
            __delay_ms(500);
        }
    }
    
    return (EXIT_SUCCESS);
}