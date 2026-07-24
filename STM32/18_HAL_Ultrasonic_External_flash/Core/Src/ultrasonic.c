/*
 * ultrasonic.c
 *
 *  Created on: 06-Jul-2026
 *      Author: Akshay Kumar
 */

#include "ultrasonic.h"
#include<stdio.h>

#define TRIG_PORT GPIOA
#define TRIG_PIN  GPIO_PIN_0

static uint32_t IC_Value1 = 0;
static uint32_t IC_Value2 = 0;

static uint8_t Is_First_Captured = 0;

static uint32_t Difference = 0;

static float Distance = 0;

//int _write(int file, char *ptr, int len)
//{
//    HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, HAL_MAX_DELAY);
//    return len;
//}

static void HCSR04_Trigger(void)
{
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);

    HAL_Delay(1);

    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_SET);

    for(volatile int i=0;i<120;i++);

    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);
}

void HCSR04_Init(void)
{
    HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);
}

float HCSR04_Read(void)
{
    HCSR04_Trigger();

    HAL_Delay(60);

    return Distance;
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	//printf("Callback\r\n");
    if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
    {
        if(Is_First_Captured == 0)
        {
            IC_Value1 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);

            Is_First_Captured = 1;

            __HAL_TIM_SET_CAPTUREPOLARITY(htim,
                                          TIM_CHANNEL_1,
                                          TIM_INPUTCHANNELPOLARITY_FALLING);
        }
        else
        {
            IC_Value2 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);

            __HAL_TIM_SET_COUNTER(htim,0);

            if(IC_Value2 > IC_Value1)
                Difference = IC_Value2 - IC_Value1;
            else
                Difference = (0xFFFF - IC_Value1) + IC_Value2;

            Distance = Difference * 0.0343f / 2.0f;

            Is_First_Captured = 0;

            __HAL_TIM_SET_CAPTUREPOLARITY(htim,
                                          TIM_CHANNEL_1,
                                          TIM_INPUTCHANNELPOLARITY_RISING);
        }
    }
}
