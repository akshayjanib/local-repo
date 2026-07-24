/*
 * ultrasonic.h
 *
 *  Created on: 08-Jul-2026
 *      Author: Charan M
 */

#ifndef INC_ULTRASONIC_H_
#define INC_ULTRASONIC_H_

#include "main.h"

extern TIM_HandleTypeDef htim2;
extern UART_HandleTypeDef huart1;
void HCSR04_Init(void);

float HCSR04_Read(void);

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim);


#endif /* INC_ULTRASONIC_H_ */
