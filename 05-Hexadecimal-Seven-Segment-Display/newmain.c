/* 
 * File:   newmain.c
 * Author: david
 *
 * Created on July 8, 2026, 5:43 PM
 */

#include <stdio.h>
#include <stdlib.h>
#include "config.h"

int main() 
{
    char sseg[16] = 
    {0x40,0x79, 0x24, 0x30,0x19,0x12,0x02,0x78,0x00,0x10,0x08,0x03,0x46,0x21,0x06,0x0E
    };
    
    // Turn off ADC
    ADCON1 = 0xff;
    
    // PORTA is input connected to DIP switches
    TRISA = 0xff;
    
    // PORTB is output connected to seven-segment display
    TRISB = 0x00;
    
    // Turn off display at the start for common anode
    LATB = 0x7F; 
    
    while (1)
    {
        LATB = sseg[PORTA & 0x0F];
    }
    
    return (EXIT_SUCCESS);
}