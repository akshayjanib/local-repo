/*
 * spi.h
 *
 *  Created on: Aug 28, 2026
 *      Author: Akshay
 */

#ifndef SPI_H_
#define SPI_H_


#include "stm32l476xx.h"

/* SPI device mode */
#define SPI_DEVICE_MODE_SLAVE      0
#define SPI_DEVICE_MODE_MASTER     1

/* SPI baud-rate prescalers */
#define SPI_SCLK_DIV2              0
#define SPI_SCLK_DIV4              1
#define SPI_SCLK_DIV8              2
#define SPI_SCLK_DIV16             3
#define SPI_SCLK_DIV32             4
#define SPI_SCLK_DIV64             5
#define SPI_SCLK_DIV128            6
#define SPI_SCLK_DIV256            7

/* SPI clock mode */
#define SPI_CPOL_LOW               0
#define SPI_CPOL_HIGH              1

#define SPI_CPHA_FIRST_EDGE        0
#define SPI_CPHA_SECOND_EDGE       1

/* SPI status flags in SPIx->SR */
#define SPI_FLAG_RXNE              (1U << 0)
#define SPI_FLAG_TXE               (1U << 1)
#define SPI_FLAG_OVR               (1U << 6)
#define SPI_FLAG_BSY               (1U << 7)

/* Driver state */
#define SPI_READY                   0
#define SPI_BUSY_IN_TXRX            1

/* Events reported to the application */
#define SPI_EVENT_TXRX_COMPLETE     1
#define SPI_EVENT_OVERRUN_ERROR     2

typedef struct
{
    uint8_t SPI_DeviceMode;
    uint8_t SPI_SclkSpeed;
    uint8_t SPI_CPOL;
    uint8_t SPI_CPHA;
} SPI_Config_t;

typedef struct
{
    SPI_RegDef_t *pSPIx;
    SPI_Config_t SPI_Config;

    uint8_t *pTxBuffer;
    uint8_t *pRxBuffer;

    uint32_t TxLen;
    uint32_t RxLen;

    uint8_t State;
} SPI_Handle_t;

void SPI_PClk_Control(SPI_RegDef_t *pSPIx, uint8_t Enable);

void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t Enable);

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName);

uint8_t SPI_TransmitReceiveIT(SPI_Handle_t *pSPIHandle,
                              uint8_t *pTxBuffer,
                              uint8_t *pRxBuffer,
                              uint32_t Len);

void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t Enable);
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint8_t Priority);

void SPI_IRQHandling(SPI_Handle_t *pSPIHandle);
void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);

void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,
                                  uint8_t Event);


#endif /* SPI_H_ */
