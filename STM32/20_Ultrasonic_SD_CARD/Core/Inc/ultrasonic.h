/*
 * ultrasonic.h
 *
 *  Created on: 09-Jul-2026
 *      Author: Charan M
 */

#ifndef INC_ULTRASONIC_H_
#define INC_ULTRASONIC_H_

#include "main.h"

void HCSR04_Init(void);
float HCSR04_ReadDistance(void);

#define TRIG_GPIO_Port GPIOA
#define TRIG_Pin	GPIO_PIN_8

#endif /* INC_ULTRASONIC_H_ */
