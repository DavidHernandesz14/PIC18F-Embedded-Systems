/* 
 * File:   newmain.c
 * Author: david
 *
 * Created on July 21, 2026, 5:40 PM
 */

#include <stdio.h>
#include <stdlib.h>
#include "config.h"
/*
 * 
 */
void main(void)
{
    // Configure analog-capable pins as digital
    ADCON1 = 0x0F;

    // RB1 (physical pin 34) = input from LM339
    TRISBbits.TRISB1 = 1;

    // RD1 (physical pin 20) = output to LED
    TRISDbits.TRISD1 = 0;

    // Start with LED OFF
    LATDbits.LATD1 = 0;

    while(1)
    {
        if(PORTBbits.RB1 == 1)
        {
            LATDbits.LATD1 = 1;  // LED ON
        }
        else
        {
            LATDbits.LATD1 = 0;  // LED OFF
        }
    }
}

