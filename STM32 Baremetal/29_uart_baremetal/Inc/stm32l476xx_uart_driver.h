/*
 * stm32l476xx_uart_driver.h
 *
 *  Created on: 04-Aug-2026
 *      Author: Akshay
 */

#ifndef STM32L476XX_UART_DRIVER_H_
#define STM32L476XX_UART_DRIVER_H_

#define USART_MODE_ONLY_TX 0
#define USART_MODE_ONLY_RX 1
#define USART_MODE_TX_RX   2

#define USART_BAUDRATE_1200    1200
#define USART_BAUDRATE_2400    2400
#define USART_BAUDRATE_9600    9600
#define USART_BAUDRATE_19200   19200
#define USART_BAUDRATE_38400   38400
#define USART_BAUDRATE_57600   57600
#define USART_BAUDRATE_115200  115200
#define USART_BAUDRATE_230400  230400
#define USART_BAUDRATE_921600  921600

#define USART_PARITY_EN_ODD   2
#define USART_PARITY_EN_EVEN  1
#define USART_PARITY_DISABLE  0

#define USART_WORDLEN_8BITS  0
#define USART_WORDLEN_9BITS  1
#define USART_WORDLEN_7BITS  2

#define USART_STOPBITS_1    0
#define USART_STOPBITS_0_5  1
#define USART_STOPBITS_2    2
#define USART_STOPBITS_1_5  3

#define USART_HW_FLOW_CTRL_NONE     0
#define USART_HW_FLOW_CTRL_CTS      1
#define USART_HW_FLOW_CTRL_RTS      2
#define USART_HW_FLOW_CTRL_CTS_RTS  3

#define USART_PE_FLAG      (1 << 0)
#define USART_FE_FLAG      (1 << 1)
#define USART_NE_FLAG      (1 << 2)
#define USART_ORE_FLAG     (1 << 3)
#define USART_IDLE_FLAG    (1 << 4)
#define USART_RXNE_FLAG    (1 << 5)
#define USART_TC_FLAG      (1 << 6)
#define USART_TXE_FLAG     (1 << 7)

/* Oversampling */
#define USART_OVERSAMPLE_16         0
#define USART_OVERSAMPLE_8          1

/* CR1 */

#define USART_CR1_UE        0
#define USART_CR1_RE        2
#define USART_CR1_TE        3
#define USART_CR1_PS        9
#define USART_CR1_PCE       10
#define USART_CR1_OVER8     15
#define USART_CR1_M0        12
#define USART_CR1_M1        28

/* CR2 */

#define USART_CR2_STOP      12

/* CR3 */

#define USART_CR3_RTSE      8
#define USART_CR3_CTSE      9

typedef struct
{
	uint8_t USART_Mode;
	uint32_t USART_BaudRate;
	uint8_t USART_NoOfStopBits;
	uint8_t USART_WordLength;
	uint8_t USART_ParityControl;
	uint8_t USART_HW_FlowControl;
	uint8_t USART_OverSampling;
}USART_Config_t;

typedef struct
{
	USART_RegDef_t *pUSARTx;
	USART_Config_t USART_Config;
}USART_Handle_t;

void USART_PClk_Control(USART_RegDef_t *pUSARTx, uint8_t enable);

void USART_Init(USART_Handle_t *pUSARTHandle);
void USART_Deinit(USART_RegDef_t *pUSARTx);
void USART_SetBaudRate(USART_RegDef_t *pUSARTx,uint32_t BaudRate);

void USART_SendData(USART_RegDef_t *pUSARTx, uint8_t *pTxData, uint32_t len);
void USART_ReceiveData(USART_RegDef_t *pUSARTx, uint8_t *pRxData, uint32_t len);
uint8_t USART_SendData_IT(USART_RegDef_t *pUSARTx, uint8_t *pTxData, uint32_t len);
uint8_t USART_ReceiveData_IT(USART_RegDef_t *pUSARTx, uint8_t *pRxData, uint32_t len);

void USART_IRQ_ITConfig(uint8_t IRQNumber, uint8_t enable);
void USART_IRQ_Priority_Config(uint8_t IRQNumber, uint8_t IRQPriority);
void USART_IRQHandling(USART_Handle_t *pUSARTHandle);

void USART_Peripheral_Control(USART_RegDef_t *pUSARTx, uint8_t enable);
uint8_t USART_GetFlag_Status(USART_RegDef_t *pUSARTx, uint32_t FlagNum);
void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName);

void USART_Application_CallbackEvent(USART_Handle_t *pUSARTHandle, uint8_t event);

#endif /* STM32L476XX_UART_DRIVER_H_ */
