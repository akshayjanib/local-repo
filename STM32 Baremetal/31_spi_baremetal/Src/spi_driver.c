/*
 * spi_driver.c
 *
 *  Created on: 27-Jul-2026
 *      Author: Charan M
 */

#include <stm32l476xx_spi_driver.h>
#include <stddef.h>

void SPI_PClk_Control(SPI_RegDef_t *pSPIx, uint8_t enable)
{
	if(enable == ENABLE)
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_EN();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_EN();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_EN();
		}
	}
	else
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_DI();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_DI();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_DI();
		}
	}
}

void SPI_Init(SPI_Handle_t *pSPIHandle)
{
    uint32_t temp_reg = 0;

    /* 1. Master/Slave */
    temp_reg |= (pSPIHandle->SPI_Config.SPI_Device_Mode << 2);

    /* 2. Bus Configuration */
    if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_FULLDUPLEX)
    {
        temp_reg &= ~(1 << 15);      // BIDIMODE = 0
        temp_reg &= ~(1 << 10);      // RXONLY = 0
    }
    else if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_HALFDUPLEX)
    {
        temp_reg |= (1 << 15);       // BIDIMODE = 1
    }
    else if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
    {
        temp_reg &= ~(1 << 15);      // BIDIMODE = 0
        temp_reg |= (1 << 10);       // RXONLY = 1
    }

    /* 3. Baud Rate */
    temp_reg |= (pSPIHandle->SPI_Config.SPI_SclkSpeed << 3);

    /* 4. CPOL */
    temp_reg |= (pSPIHandle->SPI_Config.SPI_CPOL << 1);

    /* 5. CPHA */
    temp_reg |= (pSPIHandle->SPI_Config.SPI_CPHA << 0);

    /* 6. Software Slave Management */
    temp_reg |= (pSPIHandle->SPI_Config.SPI_SSM << 9);

    if(pSPIHandle->SPI_Config.SPI_SSM == SPI_SSM_EN)
    {
        temp_reg |= (1 << 8);        // SSI = 1
    }

    /* Write CR1 */
    pSPIHandle->pSPIx->CR1 = temp_reg;

    /* ---------- Configure CR2 ---------- */

    /* Data Size */
    pSPIHandle->pSPIx->CR2 &= ~(0xF << 8);

    if(pSPIHandle->SPI_Config.SPI_DFF == SPI_DFF_8BITS)
    {
        pSPIHandle->pSPIx->CR2 |= (7 << 8);    // DS = 7 (8-bit)
        pSPIHandle->pSPIx->CR2 |= (1 << 12);   // FRXTH = 1
    }
    else
    {
        pSPIHandle->pSPIx->CR2 |= (15 << 8);   // DS = 15 (16-bit)
        pSPIHandle->pSPIx->CR2 &= ~(1 << 12);  // FRXTH = 0
    }
}

void SPI_Deinit(SPI_RegDef_t *pSPIx)
{
	if(pSPIx == SPI1)
	{
		SPI1_REG_RESET();
	}
	else if(pSPIx == SPI2)
	{
		SPI2_REG_RESET();
	}
	else if(pSPIx == SPI3)
	{
		SPI3_REG_RESET();
	}
}

uint8_t SPI_GetFlag_Status(SPI_RegDef_t *pSPIx, uint8_t FlagNum)
{
    return ((pSPIx->SR & FlagNum) ? FLAG_SET : FLAG_RESET);
}

void SPI_PeripheralControl(SPI_RegDef_t *pSPIx,uint8_t EnOrDi)
{
    if(EnOrDi)
        pSPIx->CR1 |= (1 << 6);      // SPE
    else
        pSPIx->CR1 &= ~(1 << 6);
}

void SPI_TransmitReceive(SPI_RegDef_t *pSPIx,
                         uint8_t *txBuf,
                         uint8_t *rxBuf,
                         uint32_t len)
{
    uint8_t temp;

    while(len)
    {
        /* Wait until transmit buffer is empty */
        while(!(pSPIx->SR & SPI_TXE_FLAG));

        /* Write 8-bit data */
        *((volatile uint8_t *)&pSPIx->DR) = *txBuf;

        txBuf++;

        /* Wait until receive buffer has data */
        while(!(pSPIx->SR & SPI_RXNE_FLAG));

        /* Read received byte */
        temp = *((volatile uint8_t *)&pSPIx->DR);

        if(rxBuf != NULL)
        {
            *rxBuf = temp;
            rxBuf++;
        }

        len--;
    }

    /* Wait until SPI communication is finished */
    while(pSPIx->SR & SPI_BSY_FLAG);
}
