/* 
 * File:   newmain.c
 * Author: david
 *
 * Created on July 13, 2026, 10:50 PM
 */

#include <stdio.h>
#include <stdlib.h>
#include "config.h"
/*
 * 
 */
#include <stdio.h>
#include <stdlib.h>
#include "config.h"

int main() 
{
    unsigned char sseg[16] = 
    {
        0x40, 0x79, 0x24, 0x30,
        0x19, 0x12, 0x02, 0x78,
        0x00, 0x10, 0x08, 0x03,
        0x46, 0x21, 0x06, 0x0E
    };

    unsigned char portValue;
    unsigned char number1;
    unsigned char number2;
    unsigned char sum;
    
    // Turn off analog inputs
    ADCON1 = 0xFF;

    // Turn off comparators so RA4 and RA5 work as digital outputs
    CMCON = 0x07;
    
    // PORTD input connected to DIP switches
    TRISD = 0xFF;
    
    // PORTA output connected to seven-segment display
    TRISA = 0x00;
    
    // Clear output latch first
    LATA = 0x7F;
    
    while (1)
    {
        // Read PORTD once
        portValue = PORTD;

        // First number from RD0-RD2
        number1 = portValue & 0x07;
        
        // Second number from RD4-RD6
        number2 = (portValue >> 4) & 0x07;
        
        // Add both 3-bit numbers
        sum = number1 + number2;
        
        // Display hexadecimal sum
        LATA = sseg[sum];
    }
    
    return (EXIT_SUCCESS);
}