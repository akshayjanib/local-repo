/*
 * stm32l476xx_i2c_driver.h
 *
 *  Created on: 04-Aug-2026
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

#define I2C_READY       0
#define I2C_BUSY_IN_RX  1
#define I2C_BUSY_IN_TX  2

#define I2C_FLAG_BERR        (1 << 8)
#define I2C_FLAG_ARLO        (1 << 9)
#define I2C_FLAG_OVR         (1 << 10)
#define I2C_FLAG_PECERR      (1 << 11)
#define I2C_FLAG_TIMEOUT     (1 << 12)
#define I2C_FLAG_ALERT       (1 << 13)

#define I2C_ICR_NACKCF       (1 << 4)
#define I2C_ICR_STOPCF       (1 << 5)
#define I2C_ICR_BERRCF       (1 << 8)
#define I2C_ICR_ARLOCF       (1 << 9)
#define I2C_ICR_OVRCF        (1 << 10)
#define I2C_ICR_PECCF        (1 << 11)
#define I2C_ICR_TIMOUTCF     (1 << 12)
#define I2C_ICR_ALERTCF      (1 << 13)

#define I2C_EVENT_TX_CMPLT      1
#define I2C_EVENT_RX_CMPLT      2

#define I2C_ERROR_BERR          3
#define I2C_ERROR_ARLO          4
#define I2C_ERROR_NACK          5
#define I2C_ERROR_OVR           6
#define I2C_ERROR_TIMEOUT       7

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
	uint8_t *pTxData;
	uint8_t *pRxData;
	uint32_t TxLen;
	uint32_t RxLen;
	uint8_t TxRxState;
	uint8_t DevAddr;
	uint32_t RxSize;
	uint8_t Sr;
}I2C_Handle_t;


void I2C_PClk_Control(I2C_RegDef_t *pI2Cx, uint8_t enable);

void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_Deinit(I2C_RegDef_t *pI2Cx);

void I2C_IRQ_ITConfig(uint8_t IRQNumber, uint8_t enable);
void I2C_IRQ_Priority_Config(uint8_t IRQNumber, uint8_t IRQPriority);

void I2C_Peripheral_Control(I2C_RegDef_t *pI2Cx, uint8_t enable);
uint8_t I2C_GetFlag_Status(I2C_RegDef_t *pI2Cx, uint32_t Flag);

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxData, uint32_t len, uint8_t slaveAddress, uint8_t RepeatStart);
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxData, uint32_t len, uint8_t slaveAddress, uint8_t RepeatStart);

uint8_t I2C_MasterSendData_IT(I2C_Handle_t *pI2CHandle, uint8_t *pTxData, uint32_t len, uint8_t slaveAddress, uint8_t RepeatStart);
uint8_t I2C_MasterReceiveData_IT(I2C_Handle_t *pI2CHandle, uint8_t *pRxData, uint32_t len, uint8_t slaveAddress, uint8_t RepeatStart);

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv);

void I2C_CloseSendData(I2C_Handle_t *pI2CHandle);
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle);
void I2C_EV_IRQHandler(I2C_Handle_t *pI2CHandle);
void I2C_ER_IRQHandler(I2C_Handle_t *pI2CHandle);



#endif /* STM32L476XX_I2C_DRIVER_H_ */
