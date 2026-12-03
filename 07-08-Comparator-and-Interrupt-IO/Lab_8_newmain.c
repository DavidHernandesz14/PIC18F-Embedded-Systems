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
void __interrupt() ISR(void)
{
    if (INTCON3bits.INT1IF == 1)
    {
        LATDbits.LATD1 = PORTBbits.RB1;

        if (PORTBbits.RB1 == 1)
        {
            INTCON2bits.INTEDG1 = 0;   // Next: falling edge
        }
        else
        {
            INTCON2bits.INTEDG1 = 1;   // Next: rising edge
        }

        // Clear interrupt flag
        INTCON3bits.INT1IF = 0;
    }
}

void main(void)
{
    // Configure analog-capable pins as digital
    ADCON1 = 0x0F;

    // RB1 / INT1 = input from LM339
    TRISBbits.TRISB1 = 1;

    // RD1 = output to LED
    TRISDbits.TRISD1 = 0;

    // Initial LED state
    LATDbits.LATD1 = PORTBbits.RB1;

    // Choose the opposite edge from the current RB1 state
    if (PORTBbits.RB1 == 1)
    {
        INTCON2bits.INTEDG1 = 0;
    }
    else
    {
        INTCON2bits.INTEDG1 = 1;
    }

    // Clear INT1 flag
    INTCON3bits.INT1IF = 0;

    // Enable INT1 interrupt
    INTCON3bits.INT1IE = 1;

    INTCONbits.GIE = 1;

    while(1)
    {
  
    }
}

