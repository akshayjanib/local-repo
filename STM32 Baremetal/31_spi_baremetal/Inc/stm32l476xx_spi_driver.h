/*
 * stm32l476xx_spi_driver.h
 *
 *  Created on: 29-Jul-2026
 *      Author: Charan M
 */

#ifndef STM32L476XX_SPI_DRIVER_H_
#define STM32L476XX_SPI_DRIVER_H_

#include <stm32l476xx.h>


#define SPI_DEVICE_MODE_MASTER  1
#define SPI_DEVICE_MODE_SLAVE   0

#define SPI_BUS_CONFIG_FULLDUPLEX      1
#define SPI_BUS_CONFIG_HALFDUPLEX      2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY  3

#define SPI_FPCLK_DIV2    0
#define SPI_FPCLK_DIV4    1
#define SPI_FPCLK_DIV8    2
#define SPI_FPCLK_DIV16   3
#define SPI_FPCLK_DIV32   4
#define SPI_FPCLK_DIV64   5
#define SPI_FPCLK_DIV128  6
#define SPI_FPCLK_DIV256  7

#define SPI_DFF_8BITS   0
#define SPI_DFF_16BITS  1

#define SPI_CPOL_HIGH  1
#define SPI_CPOL_LOW   0

#define SPI_CPHA_HIGH  1
#define SPI_CPHA_LOW   0

#define SPI_SSM_EN  1
#define SPI_SSM_DI  0

#define SPI_TXE_FLAG   (1 << 1)
#define SPI_RXNE_FLAG  (1 << 0)
#define SPI_BSY_FLAG   (1 << 7)


typedef struct
{
	uint8_t SPI_Device_Mode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_DFF;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
	uint8_t SPI_SSM;
}SPI_Config_t;

typedef struct
{
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t CRCPR;
	volatile uint32_t RXCRCR;
	volatile uint32_t TXCRCR;
}SPI_RegDef_t;


typedef struct
{
	SPI_RegDef_t *pSPIx;
	SPI_Config_t  SPI_Config;
}SPI_Handle_t;

void SPI_PClk_Control(SPI_RegDef_t *pSPIx, uint8_t enable);

void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_Deinit(SPI_RegDef_t *pSPIx);

void SPI_TransmitReceive(SPI_RegDef_t *pSPIx,
                         uint8_t *txBuf,
                         uint8_t *rxBuf,
                         uint32_t len);
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx,uint8_t EnOrDi);
uint8_t SPI_GetFlag_Status(SPI_RegDef_t *pSPIx, uint8_t FlagNum);

void SPI_IRQ_ITConfig(uint8_t IRQNumber, uint8_t enable);
void SPI_IRQ_Priority_Config(uint8_t IRQNumber, uint8_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pSPIHandle);

#endif /* STM32L476XX_SPI_DRIVER_H_ */
