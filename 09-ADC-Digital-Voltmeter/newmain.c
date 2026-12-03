/* 
 * File:   newmain.c
 * Author: david
 *
 * Created on July 27, 2026, 10:12 PM
 */

#include <xc.h>
#include <stdint.h>
#include "config.h"

#define _XTAL_FREQ 1000000UL

void ADC_Init(void);
uint16_t ADC_Read(void);

void main(void)
{
    uint16_t adcValue;
    uint8_t voltageTenths;
    uint8_t wholeDigit;
    uint8_t fractionalDigit;

    OSCCONbits.IRCF = 0b100;
    OSCCONbits.SCS = 0b10;

    TRISAbits.TRISA0 = 1;

    TRISB = 0x00;
    LATB = 0x00;

    ADC_Init();

    while (1)
    {
        adcValue = ADC_Read();

        voltageTenths =
            (uint8_t)(((uint32_t)adcValue * 50UL + 511UL) / 1023UL);

        wholeDigit = voltageTenths / 10;
        fractionalDigit = voltageTenths % 10;

        LATB = (uint8_t)((wholeDigit << 4) | fractionalDigit);

        __delay_ms(100);
    }
}

void ADC_Init(void)
{
    ADCON1 = 0x0E;

    ADCON2 = 0x81;

    ADCON0 = 0x01;
}

uint16_t ADC_Read(void)
{
    __delay_us(25);

    ADCON0bits.GO = 1;

    while (ADCON0bits.GO == 1)
    {
    }

    return ((uint16_t)ADRESH << 8) | ADRESL;
}
