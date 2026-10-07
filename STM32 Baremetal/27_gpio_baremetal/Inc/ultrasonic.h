/*
 * ultrasonic.h
 *
 *  Created on: 20-Jul-2026
 *      Author: Charan M
 */

#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include "stm32l476xx_gpio_driver.h"

#define ULTRASONIC_TRIG_PORT   GPIOA
#define ULTRASONIC_TRIG_PIN    0

#define ULTRASONIC_ECHO_PORT   GPIOA
#define ULTRASONIC_ECHO_PIN    1


void Ultrasonic_Init(void);
float Ultrasonic_Read(void);

#endif /* ULTRASONIC_H_ */
