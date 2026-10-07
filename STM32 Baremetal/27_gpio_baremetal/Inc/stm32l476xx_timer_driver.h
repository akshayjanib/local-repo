/*
 * stm32l476xx_timer_driver.h
 *
 *  Created on: 20-Jul-2026
 *      Author: Akshay
 */

#ifndef STM32L476XX_TIMER_DRIVER_H_
#define STM32L476XX_TIMER_DRIVER_H_

void TIM2_Init_1MHz(void);
void delay_us(uint32_t us);
void delay_ms(uint32_t ms);

#endif /* STM32L476XX_TIMER_DRIVER_H_ */
