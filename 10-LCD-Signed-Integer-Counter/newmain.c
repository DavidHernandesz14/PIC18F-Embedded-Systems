/*
 * File:   newmain.c
 * Author: david
 *
 * Created on July 29, 2026, 9:19 PM
 */


#include <stdio.h>
#include <stdlib.h>
#include "config.h"
#include "LiquidCrystal.h"

#define _XTAL_FREQ 1000000

// Active-low pushbuttons
#define INCREMENT_BUTTON PORTBbits.RB0
#define DECREMENT_BUTTON PORTBbits.RB1
#define RESET_BUTTON     PORTBbits.RB2

/*
 * Displays the current counter value.
 */
void display_counter(int counter)
{
    clear();

    print("Counter:");

    setCursor(0, 1);
    print_int(counter);
}

int main(void)
{
    int counter = 0;

    /*
     * Set the internal oscillator to 1 MHz.
     * This matches _XTAL_FREQ.
     */
    OSCCONbits.IRCF = 0b100;

    // Configure analog-capable pins as digital
    ADCON1 = 0x0F;

    // Disable comparators
    CMCON = 0x07;

    /*
     * LCD data pins:
     * RA0 through RA7 are outputs.
     */
    TRISA = 0x00;
    LATA = 0x00;

    /*
     * LCD control pins:
     * RD0 = RS
     * RD1 = RW
     * RD2 = E
     */
    TRISD = 0x00;
    LATD = 0x00;

    /*
     * Pushbuttons:
     * RB0 = increment
     * RB1 = decrement
     * RB2 = reset
     *
     * 1 means input.
     */
    TRISBbits.TRISB0 = 1;
    TRISBbits.TRISB1 = 1;
    TRISBbits.TRISB2 = 1;

    // Connect the driver to PORTA and PORTD
    pin_setup(&PORTA, &PORTD);

    // Initialize a 16-column, 2-row LCD
    begin(16, 2, LCD_5x8DOTS);

    // Display the starting value
    display_counter(counter);

    while (1)
    {
        /*
         * Increment button
         * Button reads 0 when pressed.
         */
        if (INCREMENT_BUTTON == 0)
        {
            __delay_ms(20);

            if (INCREMENT_BUTTON == 0)
            {
                counter++;
                display_counter(counter);

                // Wait until the button is released
                while (INCREMENT_BUTTON == 0);
                __delay_ms(20);
            }
        }

        /*
         * Decrement button
         */
        if (DECREMENT_BUTTON == 0)
        {
            __delay_ms(20);

            if (DECREMENT_BUTTON == 0)
            {
                counter--;
                display_counter(counter);

                while (DECREMENT_BUTTON == 0);
                __delay_ms(20);
            }
        }

        /*
         * Reset button
         */
        if (RESET_BUTTON == 0)
        {
            __delay_ms(20);

            if (RESET_BUTTON == 0)
            {
                counter = 0;
                display_counter(counter);

                while (RESET_BUTTON == 0);
                __delay_ms(20);
            }
        }
    }

    return 0;
}
