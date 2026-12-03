/*
 * File:   newmain.c
 * Author: david
 *
 * Created on July 7, 2026, 11:22 PM
 */

#include <stdio.h>
#include <stdlib.h>
#include "config.h"

#define LEDC LATCbits.LATC0
#define SWITCHC PORTCbits.RC1

#define LEDD LATDbits.LATD0
#define SWITCHD PORTDbits.RD1

int main() 
{
    ADCON1 = 0xff;      // Turn off ADC, make pins digital
    
    TRISC = 0x02;       // RC1 input, RC0 output
    TRISD = 0x02;       // RD1 input, RD0 output

    LEDC = 1;           // LED off at start, active LOW
    LEDD = 1;           // LED off at start, active LOW
   
    while (1)
    {
        LEDC = SWITCHC;
        LEDD = SWITCHD;
    }

    return (EXIT_SUCCESS);
}