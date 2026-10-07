/*
 * ultrasonic.c
 *
 *  Created on: Jul 21, 2026
 *      Author: Akshay
 */

#include "ultrasonic.h"
#include "GPIO_Driver_header.h"

extern void delay_us(uint32_t us);

void Ultrasonic_Init(void)
{

    GPIO_Handle_t trig;
    GPIO_Handle_t echo;

    GPIO_PeriClockControl(GPIOA, ENABLE);
    trig.pGPIOx = ULTRASONIC_TRIG_PORT;
    trig.GPIO_PinConfig.GPIO_PinNumber = ULTRASONIC_TRIG_PIN;
    trig.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    trig.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    trig.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    trig.GPIO_PinConfig.GPIO_PinPUPDControl = GPIO_NO_PUPD;
    GPIO_Init(&trig);


    echo.pGPIOx = ULTRASONIC_ECHO_PORT;
    echo.GPIO_PinConfig.GPIO_PinNumber = ULTRASONIC_ECHO_PIN;
    echo.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
    echo.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    echo.GPIO_PinConfig.GPIO_PinPUPDControl = GPIO_NO_PUPD;
    GPIO_Init(&echo);

    GPIO_WriteToOutputPin(ULTRASONIC_TRIG_PORT,
                          ULTRASONIC_TRIG_PIN,
                          GPIO_PIN_RESET);
}

void Ultrasonic_Trigger(void)
{

    GPIO_WriteToOutputPin(ULTRASONIC_TRIG_PORT,
                          ULTRASONIC_TRIG_PIN,
                          GPIO_PIN_SET);

    delay_us(10);

    GPIO_WriteToOutputPin(ULTRASONIC_TRIG_PORT,
                          ULTRASONIC_TRIG_PIN,
                          GPIO_PIN_RESET);

}

float Ultrasonic_Read(void)
{
    uint32_t start;
    uint32_t end;
    uint32_t pulse;

    Ultrasonic_Trigger();

    while(GPIO_ReadFromInputPin(ULTRASONIC_ECHO_PORT,
                                ULTRASONIC_ECHO_PIN) == 0);

    start = TIM2->CNT;

    while(GPIO_ReadFromInputPin(ULTRASONIC_ECHO_PORT,
                                ULTRASONIC_ECHO_PIN) == 1);

    end = TIM2->CNT;

    pulse = end - start;

    return (pulse / 58.0f);

}
