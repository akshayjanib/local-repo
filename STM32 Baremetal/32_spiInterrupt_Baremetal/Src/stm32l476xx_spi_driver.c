/*
 * stm32l476xx_spi_driver.c
 *
 *  Created on: 03-Aug-2026
 *      Author: Akshay
 */
#include "stm32l476xx.h"
#include "stm32l476xx_gpio_driver.h"
#include "stm32l476xx_spi_driver.h"

/*
 * Enable/Disable Peripheral Clock
 */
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


/*
 * Initialize SPI Peripheral
 */
void SPI_Init(SPI_Handle_t *pSPIHandle)
{
    uint32_t tempreg = 0;

    /* Enable Peripheral Clock */
    SPI_PClk_Control(pSPIHandle->pSPIx, ENABLE);

    /*************** Configure CR1 ****************/

    /* Device Mode */
    tempreg |= (pSPIHandle->SPI_Config.SPI_DeviceMode << SPI_CR1_MSTR);

    /* Bus Configuration */
    switch(pSPIHandle->SPI_Config.SPI_BusConfig)
    {
        case SPI_BUS_CONFIG_FULL_DUPLEX:

            tempreg &= ~(1 << SPI_CR1_BIDIMODE);
            tempreg &= ~(1 << SPI_CR1_RXONLY);
            break;

        case SPI_BUS_CONFIG_HALF_DUPLEX:

            tempreg |= (1 << SPI_CR1_BIDIMODE);
            break;

        case SPI_BUS_CONFIG_SIMPLEX_RX:

            tempreg &= ~(1 << SPI_CR1_BIDIMODE);
            tempreg |= (1 << SPI_CR1_RXONLY);
            break;
    }

    /* Baud Rate */
    tempreg |= (pSPIHandle->SPI_Config.SPI_SclkSpeed << SPI_CR1_BR_Pos);

    /* DFF */
    tempreg |= (pSPIHandle->SPI_Config.SPI_DFF << SPI_CR1_DFF);

    /* CPOL */
    tempreg |= (pSPIHandle->SPI_Config.SPI_CPOL << SPI_CR1_CPOL);

    /* CPHA */
    tempreg |= (pSPIHandle->SPI_Config.SPI_CPHA << SPI_CR1_CPHA);

    /* Software Slave Management */
    if(pSPIHandle->SPI_Config.SPI_SSM == SPI_SSM_ENABLE)
    {
        tempreg |= (1 << SPI_CR1_SSM);
        tempreg |= (1 << SPI_CR1_SSI);
    }
    else
    {
        tempreg &= ~(1 << SPI_CR1_SSM);
    }

    /* Write Configuration */
    pSPIHandle->pSPIx->CR1 = tempreg;

    /*************** Reset Driver State ****************/

    pSPIHandle->pTxBuffer = NULL;
    pSPIHandle->pRxBuffer = NULL;

    pSPIHandle->TxLen = 0;
    pSPIHandle->RxLen = 0;

    pSPIHandle->TxState = SPI_READY;
    pSPIHandle->RxState = SPI_READY;
}


/*
 * Deinitialize SPI Peripheral
 */
void SPI_DeInit(SPI_RegDef_t *pSPIx)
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

/**********************************************************************
 * Enable / Disable SPI Peripheral
 **********************************************************************/

void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t Enable)
{
    if(Enable == ENABLE)
    {
        pSPIx->CR1 |= (1 << SPI_CR1_SPE);
    }
    else
    {
        /*
         * It is recommended to disable SPI only when BSY = 0
         * Caller should ensure the peripheral is idle.
         */
        pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
    }
}


/**********************************************************************
 * Software Slave Management (SSI Bit)
 **********************************************************************/

void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t Enable)
{
    if(Enable == ENABLE)
    {
        pSPIx->CR1 |= (1 << SPI_CR1_SSI);
    }
    else
    {
        pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
    }
}


/**********************************************************************
 * Slave Select Output Enable (SSOE Bit)
 *
 * Used only in Master mode with Hardware NSS management.
 **********************************************************************/

void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t Enable)
{
    if(Enable == ENABLE)
    {
        pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
    }
    else
    {
        pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
    }
}


/**********************************************************************
 * Get SPI Flag Status
 **********************************************************************/

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx,
                          uint32_t FlagName)
{
    if(pSPIx->SR & FlagName)
    {
        return FLAG_SET;
    }

    return FLAG_RESET;
}

/**********************************************************************
 * Blocking Transmit
 **********************************************************************/

void SPI_SendData(SPI_RegDef_t *pSPIx,
                  uint8_t *pTxBuffer,
                  uint32_t Len)
{
    while(Len > 0)
    {
        /* Wait until TX buffer is empty */
        while(SPI_GetFlagStatus(pSPIx, SPI_FLAG_TXE) == FLAG_RESET);

        /*------------------16-bit------------------*/
        if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
        {
            /* Make sure at least 2 bytes remain */
            if(Len < 2)
            {
                break;
            }

            pSPIx->DR = *((uint16_t *)pTxBuffer);

            pTxBuffer += 2;
            Len -= 2;
        }

        /*------------------8-bit-------------------*/
        else
        {
            *((volatile uint8_t *)&pSPIx->DR) = *pTxBuffer;

            pTxBuffer++;
            Len--;
        }
    }

    /*
     * Wait until transmission actually finishes.
     *
     * TXE only means the data register is empty.
     * BSY guarantees the shift register is also empty.
     */
    while(SPI_GetFlagStatus(pSPIx, SPI_FLAG_BSY) == FLAG_SET);
}


/**********************************************************************
 * Blocking Receive
 **********************************************************************/

void SPI_ReceiveData(SPI_RegDef_t *pSPIx,
                     uint8_t *pRxBuffer,
                     uint32_t Len)
{
    while(Len > 0)
    {
        /* Wait until data is received */
        while(SPI_GetFlagStatus(pSPIx, SPI_FLAG_RXNE) == FLAG_RESET);

        /*------------------16-bit------------------*/
        if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
        {
            if(Len < 2)
            {
                break;
            }

            *((uint16_t *)pRxBuffer) = pSPIx->DR;

            pRxBuffer += 2;
            Len -= 2;
        }

        /*------------------8-bit-------------------*/
        else
        {
            *pRxBuffer = *((volatile uint8_t *)&pSPIx->DR);

            pRxBuffer++;
            Len--;
        }
    }
}

/**********************************************************************
 * Interrupt Based Transmit
 **********************************************************************/

uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle,
                       uint8_t *pTxBuffer,
                       uint32_t Len)
{
    uint8_t state = pSPIHandle->TxState;

    /* SPI Busy ? */
    if(state != SPI_READY)
    {
        return state;
    }

    /* Save transmit information */
    pSPIHandle->pTxBuffer = pTxBuffer;
    pSPIHandle->TxLen     = Len;

    /* Mark peripheral busy */
    pSPIHandle->TxState = SPI_BUSY_IN_TX;

    /* Enable TXE interrupt */
    pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);

    return SPI_READY;
}

/**********************************************************************
 * Interrupt Based Receive
 **********************************************************************/

uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle,
                          uint8_t *pRxBuffer,
                          uint32_t Len)
{
    uint8_t state = pSPIHandle->RxState;

    /* SPI Busy ? */
    if(state != SPI_READY)
    {
        return state;
    }

    /* Save receive information */
    pSPIHandle->pRxBuffer = pRxBuffer;
    pSPIHandle->RxLen     = Len;

    /* Mark peripheral busy */
    pSPIHandle->RxState = SPI_BUSY_IN_RX;

    /* Enable RXNE interrupt */
    pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE);

    return SPI_READY;
}

/**********************************************************************
 * Interrupt Based Full Duplex Transfer
 **********************************************************************/

uint8_t SPI_TransmitReceiveIT(SPI_Handle_t *pSPIHandle,
                              uint8_t *pTxBuffer,
                              uint8_t *pRxBuffer,
                              uint32_t Len)
{
    if((pSPIHandle->TxState != SPI_READY) ||
       (pSPIHandle->RxState != SPI_READY))
    {
        return SPI_BUSY_IN_TXRX;
    }

    /* Save buffers */
    pSPIHandle->pTxBuffer = pTxBuffer;
    pSPIHandle->pRxBuffer = pRxBuffer;

    /* Save lengths */
    pSPIHandle->TxLen = Len;
    pSPIHandle->RxLen = Len;

    /* Mark both states busy */
    pSPIHandle->TxState = SPI_BUSY_IN_TXRX;
    pSPIHandle->RxState = SPI_BUSY_IN_TXRX;

    /*
     * Enable RXNE interrupt first.
     * This avoids missing the first received byte on
     * very fast SPI clocks.
     */
    pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE);

    /* Enable TXE interrupt */
    pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);

    return SPI_READY;
}

/**********************************************************************
 * TXE Interrupt Handler
 **********************************************************************/

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
    /*------------------16-bit Mode------------------*/
    if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
    {
        pSPIHandle->pSPIx->DR =
                *((uint16_t *)pSPIHandle->pTxBuffer);

        pSPIHandle->pTxBuffer += 2;
        pSPIHandle->TxLen -= 2;
    }

    /*------------------8-bit Mode-------------------*/
    else
    {
        *((volatile uint8_t *)&pSPIHandle->pSPIx->DR) =
                *pSPIHandle->pTxBuffer;

        pSPIHandle->pTxBuffer++;
        pSPIHandle->TxLen--;
    }

    /*
     * Transmission Complete ?
     */
    if(pSPIHandle->TxLen == 0)
    {
        /*
         * Disable TXE interrupt
         */
        //pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);

        /*
         * TX Only
         */
        if(pSPIHandle->TxState == SPI_BUSY_IN_TX)
        {
            SPI_CloseTransmission(pSPIHandle);

            SPI_ApplicationEventCallback(
                    pSPIHandle,
                    SPI_EVENT_TX_COMPLETE);
        }

        /*
         * For TXRX:
         * Wait until RX also completes.
         */
    }
}

/**********************************************************************
 * RXNE Interrupt Handler
 **********************************************************************/
volatile uint32_t rx_complete = 0;
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle)
{

    /*------------------16-bit Mode------------------*/
    if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
    {
        *((uint16_t *)pSPIHandle->pRxBuffer) =
                pSPIHandle->pSPIx->DR;

        pSPIHandle->pRxBuffer += 2;
        pSPIHandle->RxLen -= 2;
    }

    /*------------------8-bit Mode-------------------*/
    else
    {
        *pSPIHandle->pRxBuffer =
            *((volatile uint8_t *)&pSPIHandle->pSPIx->DR);

        pSPIHandle->pRxBuffer++;
        pSPIHandle->RxLen--;
    }

    /*
     * Reception Complete ?
     */
    if(pSPIHandle->RxLen == 0)
    {
        /*
         * Disable RX interrupt
         */
        pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);

        /*
         * RX Only
         */
        if(pSPIHandle->RxState == SPI_BUSY_IN_RX)
        {
            SPI_CloseReception(pSPIHandle);

            SPI_ApplicationEventCallback(
                    pSPIHandle,
                    SPI_EVENT_RX_COMPLETE);
        }

        /*
         * TXRX
         */
        else if(pSPIHandle->RxState == SPI_BUSY_IN_TXRX)
        {
            /*
             * TX interrupt has already finished.
             * Close both.
             */
            SPI_CloseTransmitReceive(pSPIHandle);

            SPI_ApplicationEventCallback(
                    pSPIHandle,
                    SPI_EVENT_TXRX_COMPLETE);
        }
    }
    if(pSPIHandle->RxLen == 0)
    {
        rx_complete = 1;

        pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);

        if(pSPIHandle->RxState == SPI_BUSY_IN_RX)
        {
            SPI_CloseReception(pSPIHandle);

            SPI_ApplicationEventCallback(
                    pSPIHandle,
                    SPI_EVENT_RX_COMPLETE);
        }
        else if(pSPIHandle->RxState == SPI_BUSY_IN_TXRX)
        {
            SPI_CloseTransmitReceive(pSPIHandle);

            SPI_ApplicationEventCallback(
                    pSPIHandle,
                    SPI_EVENT_TXRX_COMPLETE);
        }
    }
}

///**********************************************************************
// * OVR Interrupt Handler
// **********************************************************************/
//
//static void spi_ovr_interrupt_handle(SPI_Handle_t *pSPIHandle)
//{
//    /*
//     * Don't clear OVR while transmission
//     * is still active.
//     */
//    if((pSPIHandle->TxState != SPI_BUSY_IN_TX) &&
//       (pSPIHandle->TxState != SPI_BUSY_IN_TXRX))
//    {
//        SPI_ClearOVRFlag(pSPIHandle->pSPIx);
//    }
//
//    SPI_ApplicationEventCallback(
//            pSPIHandle,
//            SPI_EVENT_OVERRUN_ERROR);
//}

/**********************************************************************
 * SPI Interrupt Dispatcher
 **********************************************************************/
volatile uint32_t txe_irq = 0;
volatile uint32_t rxne_irq = 0;
volatile uint32_t ovr_irq = 0;

void SPI_IRQHandling(SPI_Handle_t *pSPIHandle)
{
    uint8_t temp1,temp2;

    temp1 = pSPIHandle->pSPIx->SR & SPI_FLAG_TXE;
    temp2 = pSPIHandle->pSPIx->CR2 & (1<<SPI_CR2_TXEIE);

    if(temp1 && temp2)
    {
        spi_txe_interrupt_handle(pSPIHandle);
    }

    /* RXNE */

    temp1 = pSPIHandle->pSPIx->SR & SPI_FLAG_RXNE;
    temp2 = pSPIHandle->pSPIx->CR2 & (1<<SPI_CR2_RXNEIE);

    if(temp1 && temp2)
    {
        spi_rxne_interrupt_handle(pSPIHandle);
    }
}

/**********************************************************************
 * Close TX
 **********************************************************************/

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle)
{
    /* Disable TXE interrupt */
    pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);
    pSPIHandle->pSPIx->CR2 &= ~(1 << 6);   // RXNEIE disable

    pSPIHandle->pTxBuffer = NULL;
    pSPIHandle->TxLen = 0;

    pSPIHandle->TxState = SPI_READY;
}

/**********************************************************************
 * Close RX
 **********************************************************************/

void SPI_CloseReception(SPI_Handle_t *pSPIHandle)
{
    /* Disable RXNE interrupt */
    pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);

    pSPIHandle->pRxBuffer = NULL;
    pSPIHandle->RxLen = 0;

    pSPIHandle->RxState = SPI_READY;
}

/**********************************************************************
 * Close Full Duplex Transfer
 **********************************************************************/

void SPI_CloseTransmitReceive(SPI_Handle_t *pSPIHandle)
{
    /* Disable interrupts */
    pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);
    pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);

    pSPIHandle->pTxBuffer = NULL;
    pSPIHandle->pRxBuffer = NULL;

    pSPIHandle->TxLen = 0;
    pSPIHandle->RxLen = 0;

    pSPIHandle->TxState = SPI_READY;
    pSPIHandle->RxState = SPI_READY;
}

/**********************************************************************
 * Clear OVR Flag
 **********************************************************************/

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx)
{
    volatile uint16_t temp;

    temp = pSPIx->DR;
    temp = pSPIx->SR;

    (void)temp;
}

/**********************************************************************
 * Configure NVIC Interrupt Enable/Disable
 **********************************************************************/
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
        else if(IRQNumber < 96)
        {
            NVIC_ISER2 |= (1U << (IRQNumber % 64));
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
        else if(IRQNumber < 96)
        {
            NVIC_ICER2 |= (1U << (IRQNumber % 64));
        }
    }
}

/**********************************************************************
 * Configure NVIC Interrupt Priority
 **********************************************************************/
void SPI_IRQPriorityConfig(uint8_t IRQNumber,
                           uint8_t Priority)
{
    NVIC_PR_BASEADDR[IRQNumber] =
            (Priority << (8 - NO_PR_BITS_IMPLEMENTED));
}
/**********************************************************************
 * Weak Callback
 **********************************************************************/

__attribute__((weak))
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,
                                  uint8_t Event)
{
    /* User implements this function */
}
