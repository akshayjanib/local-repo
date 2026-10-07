/*
 * stm32f407xx_timer_driver.c
 *
 *  Created on: Jul 21, 2026
 *      Author: Akshay
 */



#include "GPIO_Driver_header.h"
#include "stm32f407xx_timer_driver.h"

/*
 * Configure TIM2 so that:
 * timer clock = 1 MHz
 * 1 count = 1 microsecond
 */
void TIM2_Init_1MHz(void)
{
    // Enable TIM2 clock
    TIM2_PCLK_EN();

    // Reset counter
    TIM2->CNT = 0;

    // If APB1 timer clock is 80 MHz:
    // PSC = 80 - 1 = 79
    // 80 MHz / 80 = 1 MHz
    TIM2->PSC = 79;

    // Maximum auto-reload value
    TIM2->ARR = 0xFFFFFFFF;

    // Start the timer
    TIM2->CR1 |= (1U << 0);   // CEN = 1
}

/*
 * Delay in microseconds
 */
void delay_us(uint32_t us)
{
    uint32_t start = TIM2->CNT;

    while ((TIM2->CNT - start) < us)
    {
        // wait
    }
}

/*
 * Delay in milliseconds
 */
void delay_ms(uint32_t ms)
{
    while(ms--)
    {
        delay_us(1000);
    }
}

