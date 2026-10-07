/*
 * spi.c
 *
 *  Created on: Aug 28, 2026
 *      Author: Akshay
 */


#include "gpio.h"
#include "spi.h"
#include "stm32l476xx.h"

void SPI_PClk_Control(SPI_RegDef_t *pSPIx, uint8_t Enable)
{
    if(Enable == ENABLE)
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
    uint32_t tempreg = 0;

    SPI_PClk_Control(pSPIHandle->pSPIx, ENABLE);

    /* Master mode */
    tempreg |= (pSPIHandle->SPI_Config.SPI_DeviceMode
                << SPI_CR1_MSTR);

    /* Clock prescaler */
    tempreg |= (pSPIHandle->SPI_Config.SPI_SclkSpeed
                << SPI_CR1_BR_Pos);

    /* Clock polarity and phase */
    tempreg |= (pSPIHandle->SPI_Config.SPI_CPOL
                << SPI_CR1_CPOL);

    tempreg |= (pSPIHandle->SPI_Config.SPI_CPHA
                << SPI_CR1_CPHA);

    /*
     * Software NSS management.
     * SSI must be HIGH in master mode to avoid a mode fault.
     * The actual flash CS# is controlled manually through PA4.
     */
    tempreg |= (1U << SPI_CR1_SSM);
    tempreg |= (1U << SPI_CR1_SSI);

    /*
     * Default values used:
     * Full duplex
     * 8-bit data frame
     * MSB first
     */
    pSPIHandle->pSPIx->CR1 = tempreg;

    pSPIHandle->pTxBuffer = NULL;
    pSPIHandle->pRxBuffer = NULL;
    pSPIHandle->TxLen = 0;
    pSPIHandle->RxLen = 0;
    pSPIHandle->State = SPI_READY;
}

void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t Enable)
{
    if(Enable == ENABLE)
    {
        pSPIx->CR1 |= (1U << SPI_CR1_SPE);
    }
    else
    {
        pSPIx->CR1 &= ~(1U << SPI_CR1_SPE);
    }
}

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName)
{
    if(pSPIx->SR & FlagName)
    {
        return FLAG_SET;
    }

    return FLAG_RESET;
}

uint8_t SPI_TransmitReceiveIT(SPI_Handle_t *pSPIHandle,
                              uint8_t *pTxBuffer,
                              uint8_t *pRxBuffer,
                              uint32_t Len)
{
    if(pSPIHandle->State != SPI_READY)
    {
        return SPI_BUSY_IN_TXRX;
    }

    if((pTxBuffer == NULL) || (pRxBuffer == NULL) || (Len == 0))
    {
        return SPI_READY;
    }

    /* Store transfer information for the ISR. */
    pSPIHandle->pTxBuffer = pTxBuffer;
    pSPIHandle->pRxBuffer = pRxBuffer;
    pSPIHandle->TxLen = Len;
    pSPIHandle->RxLen = Len;
    pSPIHandle->State = SPI_BUSY_IN_TXRX;

    /*
     * Enable receive interrupt first.
     * Every SPI transmitted byte also creates one received byte.
     */
    pSPIHandle->pSPIx->CR2 |= (1U << SPI_CR2_RXNEIE);

    /* Enable overrun-error interrupt. */
    pSPIHandle->pSPIx->CR2 |= (1U << SPI_CR2_ERRIE);

    /*
     * TXE is already HIGH while idle.
     * Enabling TXEIE causes the first SPI interrupt,
     * which writes the first byte into DR.
     */
    pSPIHandle->pSPIx->CR2 |= (1U << SPI_CR2_TXEIE);

    return SPI_BUSY_IN_TXRX;
}

static void SPI_TxISRHandle(SPI_Handle_t *pSPIHandle)
{
    /* Write one byte into the SPI data register. */
    *((volatile uint8_t *)&pSPIHandle->pSPIx->DR) =
            *pSPIHandle->pTxBuffer;

    pSPIHandle->pTxBuffer++;
    pSPIHandle->TxLen--;

    if(pSPIHandle->TxLen == 0)
    {
        /*
         * TXE remains set after the final write.
         * Disable TXEIE immediately, otherwise the ISR would
         * run again and read beyond the transmit buffer.
         */
        pSPIHandle->pSPIx->CR2 &= ~(1U << SPI_CR2_TXEIE);
    }
}

static void SPI_RxISRHandle(SPI_Handle_t *pSPIHandle)
{
    /* Read one byte received through MISO. */
    *pSPIHandle->pRxBuffer =
            *((volatile uint8_t *)&pSPIHandle->pSPIx->DR);

    pSPIHandle->pRxBuffer++;
    pSPIHandle->RxLen--;

    if(pSPIHandle->RxLen == 0)
    {
        /* All expected bytes have been received. */
        pSPIHandle->pSPIx->CR2 &= ~(1U << SPI_CR2_RXNEIE);
        pSPIHandle->pSPIx->CR2 &= ~(1U << SPI_CR2_ERRIE);

        pSPIHandle->pTxBuffer = NULL;
        pSPIHandle->pRxBuffer = NULL;
        pSPIHandle->pTxLen = 0;
        pSPIHandle->RxLen = 0;
        pSPIHandle->State = SPI_READY;

        SPI_ApplicationEventCallback(
                pSPIHandle,
                SPI_EVENT_TXRX_COMPLETE);
    }
}

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx)
{
    volatile uint8_t temp;

    /*
     * STM32 clears OVR by reading DR and then SR.
     */
    temp = *((volatile uint8_t *)&pSPIx->DR);
    temp = pSPIx->SR;

    (void)temp;
}

void SPI_IRQHandling(SPI_Handle_t *pSPIHandle)
{
    uint8_t txeInterruptEnabled;
    uint8_t rxneInterruptEnabled;
    uint8_t errorInterruptEnabled;

    txeInterruptEnabled =
        (pSPIHandle->pSPIx->CR2 & (1U << SPI_CR2_TXEIE)) ? 1 : 0;

    if((pSPIHandle->pSPIx->SR & SPI_FLAG_TXE) &&
       txeInterruptEnabled &&
       (pSPIHandle->TxLen > 0))
    {
        SPI_TxISRHandle(pSPIHandle);
    }

    rxneInterruptEnabled =
        (pSPIHandle->pSPIx->CR2 & (1U << SPI_CR2_RXNEIE)) ? 1 : 0;

    if((pSPIHandle->pSPIx->SR & SPI_FLAG_RXNE) &&
       rxneInterruptEnabled &&
       (pSPIHandle->RxLen > 0))
    {
        SPI_RxISRHandle(pSPIHandle);
    }

    errorInterruptEnabled =
        (pSPIHandle->pSPIx->CR2 & (1U << SPI_CR2_ERRIE)) ? 1 : 0;

    if((pSPIHandle->pSPIx->SR & SPI_FLAG_OVR) &&
       errorInterruptEnabled)
    {
        SPI_ClearOVRFlag(pSPIHandle->pSPIx);

        pSPIHandle->pSPIx->CR2 &=
            ~((1U << SPI_CR2_TXEIE) |
              (1U << SPI_CR2_RXNEIE) |
              (1U << SPI_CR2_ERRIE));

        pSPIHandle->pTxBuffer = NULL;
        pSPIHandle->pRxBuffer = NULL;
        pSPIHandle->TxLen = 0;
        pSPIHandle->RxLen = 0;
        pSPIHandle->State = SPI_READY;

        SPI_ApplicationEventCallback(
                pSPIHandle,
                SPI_EVENT_OVERRUN_ERROR);
    }
}

void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t Enable)
{
    if(Enable == ENABLE)
    {
        if(IRQNumber <= 31)
        {
            NVIC_ISER0 |= (1U << IRQNumber);
        }
        else if(IRQNumber < 64)
        {
            NVIC_ISER1 |= (1U << (IRQNumber % 32));
        }
    }
    else
    {
        if(IRQNumber <= 31)
        {
            NVIC_ICER0 |= (1U << IRQNumber);
        }
        else if(IRQNumber < 64)
        {
            NVIC_ICER1 |= (1U << (IRQNumber % 32));
        }
    }
}

void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint8_t Priority)
{
    NVIC_PR_BASEADDR[IRQNumber] =
        (Priority << (8 - NO_PR_BITS_IMPLEMENTED));
}

__attribute__((weak))
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,
                                  uint8_t Event)
{
    (void)pSPIHandle;
    (void)Event;
}
