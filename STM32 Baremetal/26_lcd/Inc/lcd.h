/*
 * lcd.h
 *
 *  Created on: 26-Aug-2026
 *      Author: Akshay
 */

#ifndef LCD_H_
#define LCD_H_

#ifndef LCD_H
#define LCD_H

#include <stdint.h>

void LCD_Init(void);
void LCD_Command(uint8_t cmd);
void LCD_Data(uint8_t data);
void LCD_String(char *str);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row,uint8_t col);

#endif

#endif /* LCD_H_ */
