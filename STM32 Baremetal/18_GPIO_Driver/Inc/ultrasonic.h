/*
 * ultrasonic.h
 *
 *  Created on: Jul 21, 2026
 *      Author: Akshay
 */

#ifndef INC_ULTRASONIC_H_
#define INC_ULTRASONIC_H_
#include "stm32f407xx_gpio_driver.h"

#define ULTRASONIC_TRIG_PORT   GPIOA
#define ULTRASONIC_TRIG_PIN    0

#define ULTRASONIC_ECHO_PORT   GPIOA
#define ULTRASONIC_ECHO_PIN    1


void Ultrasonic_Init(void);
float Ultrasonic_Read(void);


#endif /* INC_ULTRASONIC_H_ */
