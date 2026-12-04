/* 
 * File:   newmain.c
 * Author: david
 *
 * Created on July 25, 2026, 9:46 PM
 */

#include <xc.h>
#include <stdint.h>
#include <stdio.h>
#include "config.h"

#define _XTAL_FREQ 1000000UL

#define LCD_RS LATDbits.LATD0
#define LCD_RW LATDbits.LATD1
#define LCD_E  LATDbits.LATD2

void ADC_Init(void);
uint16_t ADC_Read(uint8_t channel);

void LCD_Init(void);
void LCD_Command(uint8_t command);
void LCD_Character(char character);
void LCD_String(const char *text);
void LCD_SetCursor(uint8_t row, uint8_t column);
void LCD_Clear(void);
void LCD_ClearLine(uint8_t row);
void LCD_DisplayOn(void);
void LCD_DisplayOff(void);

void ShowValues(int16_t value1,
                int16_t value2,
                int32_t result,
                const char *operation);

void main(void)
{
    uint16_t adcValue1;
    uint16_t adcValue2;

    int16_t value1;
    int16_t value2;
    int32_t result;

    uint8_t mode;
    uint8_t previousMode = 0xFF;

    /* Use the 1 MHz internal oscillator. */
    OSCCONbits.IRCF = 0b100;
    OSCCONbits.SCS = 0b10;

    /* RA0 and RA1 are analog inputs. */
    TRISAbits.TRISA0 = 1;
    TRISAbits.TRISA1 = 1;

    /* PORTB sends the eight LCD data bits. */
    TRISB = 0x00;
    LATB = 0x00;

    /*
     * RD0-RD2: LCD control outputs
     * RD3-RD4: DIP switch inputs
     */
    
    TRISD = 0b00011000;
    LATD = 0x00;

    ADC_Init();
    LCD_Init();

    while (1)
    {
        adcValue1 = ADC_Read(0);
        adcValue2 = ADC_Read(1);

        value1 = (int16_t)adcValue1 - 512;
        value2 = (int16_t)adcValue2 - 512;

        /*
         *  pattern:
         *
         * RD4 RD3
         *  0   0  Display off
         *  0   1  Add
         *  1   0  Subtract
         *  1   1  Multiply
         */
        mode = (PORTD >> 3) & 0x03;

        /* Clear the LCD  */
        if (mode != previousMode && mode != 0)
        {
            LCD_DisplayOn();
            LCD_Clear();
        }

        switch (mode)
        {
            case 0:
                if (previousMode != 0)
                {
                    LCD_DisplayOff();
                }
                break;

            case 1:
                result = (int32_t)value1 + (int32_t)value2;
                ShowValues(value1, value2, result, "ADD");
                break;

            case 2:
                result = (int32_t)value1 - (int32_t)value2;
                ShowValues(value1, value2, result, "SUB");
                break;

            case 3:
                result = (int32_t)value1 * (int32_t)value2;
                ShowValues(value1, value2, result, "MUL");
                break;

            default:
                break;
        }

        previousMode = mode;
        __delay_ms(150);
    }
}

void ADC_Init(void)
{
    ADCON1 = 0x0D;

    ADCON2 = 0x81;

    ADCON0 = 0x01;
}

uint16_t ADC_Read(uint8_t channel)
{
    ADCON0 = (uint8_t)((channel << 2) | 0x01);

    __delay_us(25);

    ADCON0bits.GO = 1;

    while (ADCON0bits.GO == 1)
    {
        /* Wait for conversion to finish. */
    }

    return ((uint16_t)ADRESH << 8) | ADRESL;
}

void LCD_Init(void)
{
    __delay_ms(20);

    LCD_RS = 0;
    LCD_RW = 0;
    LCD_E = 0;

    LCD_Command(0x38);   
    LCD_Command(0x0C);   
    LCD_Command(0x01);   
    LCD_Command(0x06);   
}

void LCD_Command(uint8_t command)
{
    LCD_RS = 0;
    LCD_RW = 0;

    LATB = command;

    LCD_E = 1;
    __delay_us(2);
    LCD_E = 0;

    if (command == 0x01 || command == 0x02)
    {
        __delay_ms(2);
    }
    else
    {
        __delay_us(50);
    }
}

void LCD_Character(char character)
{
    LCD_RS = 1;
    LCD_RW = 0;

    LATB = (uint8_t)character;

    LCD_E = 1;
    __delay_us(2);
    LCD_E = 0;

    __delay_us(50);
}

void LCD_String(const char *text)
{
    while (*text != '\0')
    {
        LCD_Character(*text);
        text++;
    }
}

void LCD_SetCursor(uint8_t row, uint8_t column)
{
    if (row == 1)
    {
        LCD_Command(0x80 + column);
    }
    else
    {
        LCD_Command(0xC0 + column);
    }
}

void LCD_Clear(void)
{
    LCD_Command(0x01);
}

void LCD_ClearLine(uint8_t row)
{
    LCD_SetCursor(row, 0);
    LCD_String("                ");
}

void LCD_DisplayOn(void)
{
    LCD_Command(0x0C);
}

void LCD_DisplayOff(void)
{
    LCD_Command(0x08);
}

void ShowValues(int16_t value1,
                int16_t value2,
                int32_t result,
                const char *operation)
{
    char line1[17];
    char line2[17];

    sprintf(line1, "A:%d B:%d", (int)value1, (int)value2);
    sprintf(line2, "%s:%ld", operation, (long)result);

    LCD_ClearLine(1);
    LCD_SetCursor(1, 0);
    LCD_String(line1);

    LCD_ClearLine(2);
    LCD_SetCursor(2, 0);
    LCD_String(line2);
}