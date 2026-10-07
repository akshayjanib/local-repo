/*
 * stm32l476xx_gpio_driver.h
 *
 *  Created on: 27-Jul-2026
 *      Author: Charan M
 */

#ifndef STM32L476XX_GPIO_DRIVER_H_
#define STM32L476XX_GPIO_DRIVER_H_

#include <stm32l476xx.h>

#define GPIO_INPUT_MODE    0
#define GPIO_OUTPUT_MODE   1
#define GPIO_ALTFUN_MODE   2
#define GPIO_ANALOG_MODE   3
#define GPIO_MODE_IT_FT    4
#define GPIO_MODE_IT_RT    5
#define GPIO_MODE_IT_FRT   6

#define GPIO_OP_TYPE_PP 0x00
#define GPIO_OP_TYPE_OD 0x01

#define GPIO_SPEED_LOW  0
#define GPIO_SPEED_MED  1
#define GPIO_SPEED_FAST 2
#define GPIO_SPEED_HIGH 3

#define GPIO_NO_PUPD 0
#define GPIO_PU      1
#define GPIO_PD      2

#define GPIO_PIN_NO_0  0
#define GPIO_PIN_NO_1  1
#define GPIO_PIN_NO_2  2
#define GPIO_PIN_NO_3  3
#define GPIO_PIN_NO_4  4
#define GPIO_PIN_NO_5  5
#define GPIO_PIN_NO_6  6
#define GPIO_PIN_NO_7  7
#define GPIO_PIN_NO_8  8
#define GPIO_PIN_NO_9  9
#define GPIO_PIN_NO_10 10
#define GPIO_PIN_NO_11 11
#define GPIO_PIN_NO_12 12
#define GPIO_PIN_NO_13 13
#define GPIO_PIN_NO_14 14
#define GPIO_PIN_NO_15 15

typedef struct
{
	uint8_t GPIO_PinNumber;
	uint8_t GPIO_PinMode;
	uint8_t GPIO_PinSpeed;
	uint8_t GPIO_PinPuPdControl;
	uint8_t GPIO_PinOPType;
	uint8_t GPIO_PinAltFunMode;
}GPIO_PinConfig_t;

typedef struct
{
	GPIO_RegDef_t *pGPIOx;
	GPIO_PinConfig_t GPIO_PinConfig_t;
}GPIO_Handle_t;

void GPIO_PClk_Control(GPIO_RegDef_t *pGPIOx, uint8_t enable);

void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_Deinit(GPIO_RegDef_t *pGPIOx);

uint8_t GPIO_Read_InputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_Read_InputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_Write_OutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t value);
void GPIO_Write_OutputPort(GPIO_RegDef_t *pGPIOx, uint8_t value);
void GPIO_TogglePin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);

void GPIO_IRQ_ITConfig(uint8_t IRQNumber, uint8_t enable);
void GPIO_IRQ_Priority_Config(uint8_t IRQNumber, uint8_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);


#endif /* STM32L476XX_GPIO_DRIVER_H_ */
