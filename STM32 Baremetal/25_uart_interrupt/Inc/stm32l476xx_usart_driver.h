/*
 * stm32l476xx_usart_driver.h
 *
 *  Created on: 07-Aug-2026
 *      Author: Akshay
 */

#ifndef STM32L476XX_USART_DRIVER_H_
#define STM32L476XX_USART_DRIVER_H_

#include <stm32l476xx.h>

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

/* CR2 */

#define USART_CR2_STOP      12


#define USART_READY        0
#define USART_BUSY_IN_RX   1
#define USART_BUSY_IN_TX   2

#define USART_EVENT_TX_CMPLT      1
#define USART_EVENT_RX_CMPLT      2
#define USART_EVENT_IDLE          3
#define USART_EVENT_CTS           4

#define USART_ERR_PE              5
#define USART_ERR_FE              6
#define USART_ERR_NE              7
#define USART_ERR_ORE             8

/* USART_ISR Register Bit Positions */

#define USART_ISR_PE          (1U << 0)
#define USART_ISR_FE          (1U << 1)
#define USART_ISR_NE          (1U << 2)
#define USART_ISR_ORE         (1U << 3)
#define USART_ISR_IDLE        (1U << 4)
#define USART_ISR_RXNE        (1U << 5)
#define USART_ISR_TC          (1U << 6)
#define USART_ISR_TXE         (1U << 7)
#define USART_ISR_CTSIF       (1U << 9)

/* USART_CR1 Register Bit Positions */

#define USART_CR1_UE          (1U << 0)
#define USART_CR1_RE          (1U << 2)
#define USART_CR1_TE          (1U << 3)

#define USART_CR1_IDLEIE      (1U << 4)
#define USART_CR1_RXNEIE      (1U << 5)
#define USART_CR1_TCIE        (1U << 6)
#define USART_CR1_TXEIE       (1U << 7)
#define USART_CR1_PEIE        (1U << 8)

#define USART_CR1_PS          (1U << 9)
#define USART_CR1_PCE         (1U << 10)

#define USART_CR1_M0          (1U << 12)

#define USART_CR1_OVER8       (1U << 15)

#define USART_CR1_M1          (1U << 28)

/* USART_CR3 Register Bit Positions */

#define USART_CR3_EIE         (1U << 0)

#define USART_CR3_RTSE        (1U << 8)
#define USART_CR3_CTSE        (1U << 9)
#define USART_CR3_CTSIE       (1U << 10)

/* USART_ICR Register Bit Positions */

#define USART_ICR_PECF        (1U << 0)
#define USART_ICR_FECF        (1U << 1)
#define USART_ICR_NECF        (1U << 2)
#define USART_ICR_ORECF       (1U << 3)
#define USART_ICR_IDLECF      (1U << 4)
#define USART_ICR_TCCF        (1U << 6)
#define USART_ICR_CTSCF       (1U << 9)

#define USART_CR3_EIE         (1U << 0)
#define USART_CR1_IDLEIE      (1U << 4)
#define USART_CR1_PEIE        (1U << 8)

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

    uint8_t *pTxBuffer;
    uint32_t TxLen;
    uint8_t TxBusyState;

    uint8_t *pRxBuffer;
    uint32_t RxLen;
    uint8_t RxBusyState;

}USART_Handle_t;

void USART_PClk_Control(USART_RegDef_t *pUSARTx, uint8_t enable);

void USART_Init(USART_Handle_t *pUSARTHandle);
void USART_Deinit(USART_RegDef_t *pUSARTx);
void USART_SetBaudRate(USART_RegDef_t *pUSARTx,uint32_t BaudRate);

void USART_SendData(USART_RegDef_t *pUSARTx, uint8_t *pTxData, uint32_t len);
void USART_ReceiveData(USART_RegDef_t *pUSARTx, uint8_t *pRxData, uint32_t len);
uint8_t USART_SendData_IT(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);
uint8_t USART_ReceiveData_IT(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);

void USART_IRQ_ITConfig(uint8_t IRQNumber, uint8_t enable);
void USART_IRQ_Priority_Config(uint8_t IRQNumber, uint8_t IRQPriority);
void USART_IRQHandling(USART_Handle_t *pUSARTHandle);

void USART_Peripheral_Control(USART_RegDef_t *pUSARTx, uint8_t enable);
uint8_t USART_GetFlag_Status(USART_RegDef_t *pUSARTx, uint32_t FlagNum);
void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName);

void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle, uint8_t AppEvent);

#endif /* STM32L476XX_USART_DRIVER_H_ */
