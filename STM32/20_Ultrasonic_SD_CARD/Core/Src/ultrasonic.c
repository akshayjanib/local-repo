/*
 * ultrasonic.c
 *
 *  Created on: 07-Jul-2026
 *      Author: Akshay Kumar
 */

#include "ultrasonic.h"
#include "delay.h"
#include <stdio.h>

extern TIM_HandleTypeDef htim2;

volatile uint32_t IC_Val1 = 0;
volatile uint32_t IC_Val2 = 0;

volatile uint8_t Is_First_Captured = 0;

volatile uint32_t Difference = 0;

volatile float Distance = 0;

void HCSR04_Init(void)
{
    HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);
}

static void Trigger(void)
{
    HAL_GPIO_WritePin(TRIG_GPIO_Port,
                      TRIG_Pin,
                      GPIO_PIN_RESET);

    HAL_Delay(1);

    HAL_GPIO_WritePin(TRIG_GPIO_Port,
                      TRIG_Pin,
                      GPIO_PIN_SET);

    delay_us(10);

    HAL_GPIO_WritePin(TRIG_GPIO_Port,
                      TRIG_Pin,
                      GPIO_PIN_RESET);
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
    {
        if(Is_First_Captured == 0)
        {
            IC_Val1 = HAL_TIM_ReadCapturedValue(htim,
                                                TIM_CHANNEL_1);

            Is_First_Captured = 1;

            __HAL_TIM_SET_CAPTUREPOLARITY(htim,
                                          TIM_CHANNEL_1,
                                          TIM_INPUTCHANNELPOLARITY_FALLING);
        }
        else
        {
            IC_Val2 = HAL_TIM_ReadCapturedValue(htim,
                                                TIM_CHANNEL_1);

            __HAL_TIM_SET_COUNTER(htim,0);

            if(IC_Val2 > IC_Val1)
                Difference = IC_Val2 - IC_Val1;
            else
                Difference =
                (65535 - IC_Val1) + IC_Val2;

            Distance = Difference * 0.0343f / 2.0f;

            Is_First_Captured = 0;

            __HAL_TIM_SET_CAPTUREPOLARITY(htim,
                                          TIM_CHANNEL_1,
                                          TIM_INPUTCHANNELPOLARITY_RISING);
        }
    }
}

float HCSR04_ReadDistance(void)
{
    Trigger();

    HAL_Delay(60);

    return Distance;
}

