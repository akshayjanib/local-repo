/*
 * stm32f407xx_timer_driver.h
 *
 *  Created on: Jul 21, 2026
 *      Author: Akshay
 */

#ifndef INC_STM32F407XX_TIMER_DRIVER_H_
#define INC_STM32F407XX_TIMER_DRIVER_H_

void TIM2_Init_1MHz(void);
void delay_us(uint32_t us);
void delay_ms(uint32_t ms);


#endif /* INC_STM32F407XX_TIMER_DRIVER_H_ */
