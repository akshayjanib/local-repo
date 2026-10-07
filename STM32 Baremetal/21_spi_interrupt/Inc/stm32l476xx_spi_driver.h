/*
 * stm32l476xx_spi_driver.h
 *
 *  Created on: 03-Aug-2026
 *      Author: Akshay
 */

#ifndef INC_STM32L476XX_SPI_DRIVER_H_
#define INC_STM32L476XX_SPI_DRIVER_H_

#include "stm32l476xx.h"

/**********************************************************************
 * Configuration Macros
 **********************************************************************/

/* Device Mode */
#define SPI_DEVICE_MODE_SLAVE             0
#define SPI_DEVICE_MODE_MASTER            1

/* Bus Configuration */
#define SPI_BUS_CONFIG_FULL_DUPLEX        0
#define SPI_BUS_CONFIG_HALF_DUPLEX        1
#define SPI_BUS_CONFIG_SIMPLEX_RX         2

/* Clock Speed (BR[2:0]) */
#define SPI_SCLK_DIV2                     0
#define SPI_SCLK_DIV4                     1
#define SPI_SCLK_DIV8                     2
#define SPI_SCLK_DIV16                    3
#define SPI_SCLK_DIV32                    4
#define SPI_SCLK_DIV64                    5
#define SPI_SCLK_DIV128                   6
#define SPI_SCLK_DIV256                   7

/* Data Frame Format */
#define SPI_DFF_8BIT                      0
#define SPI_DFF_16BIT                     1

/* Clock Polarity */
#define SPI_CPOL_LOW                      0
#define SPI_CPOL_HIGH                     1

/* Clock Phase */
#define SPI_CPHA_FIRST_EDGE               0
#define SPI_CPHA_SECOND_EDGE              1

/* Software Slave Management */
#define SPI_SSM_DISABLE                   0
#define SPI_SSM_ENABLE                    1

/**********************************************************************
 * SPI Flags
 **********************************************************************/

#define SPI_FLAG_RXNE                     (1 << 0)
#define SPI_FLAG_TXE                      (1 << 1)
#define SPI_FLAG_CRCERR                   (1 << 4)
#define SPI_FLAG_MODF                     (1 << 5)
#define SPI_FLAG_OVR                      (1 << 6)
#define SPI_FLAG_BSY                      (1 << 7)

/**********************************************************************
 * SPI Application States
 **********************************************************************/

#define SPI_READY                         0
#define SPI_BUSY_IN_RX                    1
#define SPI_BUSY_IN_TX                    2
#define SPI_BUSY_IN_TXRX                  3

/**********************************************************************
 * SPI Events
 **********************************************************************/

#define SPI_EVENT_TX_COMPLETE             1
#define SPI_EVENT_RX_COMPLETE             2
#define SPI_EVENT_TXRX_COMPLETE           3
#define SPI_EVENT_OVERRUN_ERROR           4
#define SPI_EVENT_MODE_FAULT              5

/**********************************************************************
 * SPI Configuration Structure
 **********************************************************************/

typedef struct
{
    uint8_t SPI_DeviceMode;
    uint8_t SPI_BusConfig;
    uint8_t SPI_SclkSpeed;
    uint8_t SPI_DFF;
    uint8_t SPI_CPOL;
    uint8_t SPI_CPHA;
    uint8_t SPI_SSM;

}SPI_Config_t;

/**********************************************************************
 * SPI Handle Structure
 **********************************************************************/

typedef struct
{
    SPI_RegDef_t *pSPIx;

    SPI_Config_t SPI_Config;

    uint8_t *pTxBuffer;
    uint8_t *pRxBuffer;

    uint32_t TxLen;
    uint32_t RxLen;

    uint8_t TxState;
    uint8_t RxState;

}SPI_Handle_t;

/**********************************************************************
 * Peripheral Clock Control
 **********************************************************************/

void SPI_PClk_Control(SPI_RegDef_t *pSPIx, uint8_t Enable);

/**********************************************************************
 * Initialization
 **********************************************************************/

void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

/**********************************************************************
 * Peripheral Control
 **********************************************************************/

void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t Enable);
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t Enable);
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t Enable);

/**********************************************************************
 * Flag APIs
 **********************************************************************/

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx,
                          uint32_t FlagName);

/**********************************************************************
 * Blocking APIs
 **********************************************************************/

void SPI_SendData(SPI_RegDef_t *pSPIx,
                  uint8_t *pTxBuffer,
                  uint32_t Len);

void SPI_ReceiveData(SPI_RegDef_t *pSPIx,
                     uint8_t *pRxBuffer,
                     uint32_t Len);

/**********************************************************************
 * Interrupt APIs
 **********************************************************************/

uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle,
                       uint8_t *pTxBuffer,
                       uint32_t Len);

uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle,
                          uint8_t *pRxBuffer,
                          uint32_t Len);

uint8_t SPI_TransmitReceiveIT(SPI_Handle_t *pSPIHandle,
                              uint8_t *pTxBuffer,
                              uint8_t *pRxBuffer,
                              uint32_t Len);

/**********************************************************************
 * IRQ Configuration
 **********************************************************************/

void SPI_IRQInterruptConfig(uint8_t IRQNumber,
                            uint8_t Enable);

void SPI_IRQPriorityConfig(uint8_t IRQNumber,
                           uint8_t Priority);

void SPI_IRQHandling(SPI_Handle_t *pSPIHandle);

/**********************************************************************
 * Close APIs
 **********************************************************************/

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle);
void SPI_CloseReception(SPI_Handle_t *pSPIHandle);
void SPI_CloseTransmitReceive(SPI_Handle_t *pSPIHandle);

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);

/**********************************************************************
 * Callback
 **********************************************************************/

void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,
                                  uint8_t Event);

#endif
