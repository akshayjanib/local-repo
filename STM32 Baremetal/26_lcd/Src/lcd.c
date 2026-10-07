/*
 * lcd.c
 *
 *  Created on: 26-Aug-2026
 *      Author: Akshay
 */


#include "lcd.h"

#define PERIPH_BASE         0x40000000UL
#define AHB2PERIPH_BASE     (PERIPH_BASE + 0x08000000UL)
#define RCC_BASE            (AHB2PERIPH_BASE + 0x1000UL)
#define GPIOA_BASE          (AHB2PERIPH_BASE + 0x0000UL)

#define RCC_AHB2ENR         (*(volatile uint32_t *)(RCC_BASE + 0x4C))
#define GPIOA_MODER         (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_ODR           (*(volatile uint32_t *)(GPIOA_BASE + 0x14))

#define RS_PIN 0
#define EN_PIN 1
#define D4_PIN 4
#define D5_PIN 5
#define D6_PIN 6
#define D7_PIN 7

static void delay(uint32_t t)
{
    while(t--);
}

static void pulseEnable(void)
{
    GPIOA_ODR |= (1<<EN_PIN);
    delay(300);
    GPIOA_ODR &= ~(1<<EN_PIN);
    delay(3000);
}

static void sendNibble(uint8_t nibble)
{
    GPIOA_ODR &= ~((1<<D4_PIN)|(1<<D5_PIN)|(1<<D6_PIN)|(1<<D7_PIN));

    if(nibble & 0x01) GPIOA_ODR |= (1<<D4_PIN);
    if(nibble & 0x02) GPIOA_ODR |= (1<<D5_PIN);
    if(nibble & 0x04) GPIOA_ODR |= (1<<D6_PIN);
    if(nibble & 0x08) GPIOA_ODR |= (1<<D7_PIN);

    pulseEnable();
}

void LCD_Command(uint8_t cmd)
{
    GPIOA_ODR &= ~(1<<RS_PIN);

    sendNibble(cmd>>4);
    sendNibble(cmd&0x0F);

    delay(5000);
}

void LCD_Data(uint8_t data)
{
    GPIOA_ODR |= (1<<RS_PIN);

    sendNibble(data>>4);
    sendNibble(data&0x0F);

    delay(5000);
}

void LCD_Init(void)
{
    RCC_AHB2ENR |= (1<<0);

    GPIOA_MODER &= ~0x0000FFFF;

    GPIOA_MODER |= (1<<(RS_PIN*2));
    GPIOA_MODER |= (1<<(EN_PIN*2));
    GPIOA_MODER |= (1<<(D4_PIN*2));
    GPIOA_MODER |= (1<<(D5_PIN*2));
    GPIOA_MODER |= (1<<(D6_PIN*2));
    GPIOA_MODER |= (1<<(D7_PIN*2));

    delay(60000);

    GPIOA_ODR &= ~(1<<RS_PIN);

    sendNibble(0x03);
    delay(30000);

    sendNibble(0x03);
    delay(10000);

    sendNibble(0x03);
    delay(10000);

    sendNibble(0x02);

    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);

    delay(10000);
}

void LCD_String(char *str)
{
    while(*str)
        LCD_Data(*str++);
}

void LCD_Clear(void)
{
    LCD_Command(0x01);
}

void LCD_SetCursor(uint8_t row,uint8_t col)
{
    uint8_t addr;

    if(row==0)
        addr=0x80+col;
    else
        addr=0xC0+col;

    LCD_Command(addr);
}
