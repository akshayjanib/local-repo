/*
 * stm32l476xx_i2c_driver.h
 *
 *  Created on: 03-Aug-2026
 *      Author: Akshay
 */

#ifndef STM32L476XX_I2C_DRIVER_H_
#define STM32L476XX_I2C_DRIVER_H_

#include <stm32l476xx.h>

#define I2C_SCL_SPEED_STANDARD  100000
#define I2C_SCL_SPEED_FASTMODE  400000

#define I2C_ACK_ENABLE  1
#define I2C_ACK_DISABLE 0

#define I2C_FASTMODE_DUTY_2      0
#define I2C_FASTMODE_DUTY_9DIV6  1

#define I2C_FLAG_TXIS    (1 << 1)
#define I2C_FLAG_TXE     (1 << 0)
#define I2C_FLAG_RXNE    (1 << 2)
#define I2C_FLAG_STOPF   (1 << 5)
#define I2C_FLAG_TC      (1 << 6)
#define I2C_FLAG_BUSY    (1 << 15)
#define I2C_FLAG_NACKF   (1 << 4)

typedef struct
{
	uint32_t I2C_SCLSpeed;
	uint8_t I2C_Device_Address;
	uint8_t I2C_ACKControl;
	uint16_t I2C_FMDutyCycle;
}I2C_Config_t;

typedef struct
{
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t I2C_Config;
}I2C_Handle_t;


void I2C_PClk_Control(I2C_RegDef_t *pI2Cx, uint8_t enable);

void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_Deinit(I2C_RegDef_t *pI2Cx);

void I2C_IRQ_ITConfig(uint8_t IRQNumber, uint8_t enable);
void I2C_IRQ_Priority_Config(uint8_t IRQNumber, uint8_t IRQPriority);

void I2C_Peripheral_Control(I2C_RegDef_t *pI2Cx, uint8_t enable);
uint8_t I2C_GetFlag_Status(I2C_RegDef_t *pI2Cx, uint32_t Flag);

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxData, uint32_t len, uint8_t slaveAddress);
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxData, uint32_t len, uint8_t slaveAddress);

void I2C_Application_EventCallback(I2C_Handle_t *pI2CHandle, uint8_t event);

#endif /* STM32L476XX_I2C_DRIVER_H_ */
