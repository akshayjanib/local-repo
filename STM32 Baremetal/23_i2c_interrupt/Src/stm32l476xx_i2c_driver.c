/*
 * stm32l476xx_i2c_driver.c
 *
 *  Created on: 04-Aug-2026
 *      Author: Akshay
 */


#include <stm32l476xx.h>
#include<stm32l476xx_i2c_driver.h>

void I2C_PClk_Control(I2C_RegDef_t *pI2Cx, uint8_t enable)
{
	if(enable == ENABLE)
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_EN();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_EN();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_EN();
		}
	}
	else
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_DI();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_DI();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_DI();
		}
	}
}

void I2C_Peripheral_Control(I2C_RegDef_t *pI2Cx, uint8_t enable)
{
    if(enable == ENABLE)
    {
        /* Enable I2C Peripheral */
        pI2Cx->CR1 |= (1 << 0);    // PE = 1
    }
    else
    {
        /* Disable I2C Peripheral */
        pI2Cx->CR1 &= ~(1 << 0);   // PE = 0
    }
}

void I2C_Init(I2C_Handle_t *pI2CHandle)
{

    /*------------------------------------------------------*/
    /*  Configure TIMING Register                         */
    /*------------------------------------------------------*/

    if(pI2CHandle->I2C_Config.I2C_SCLSpeed == I2C_SCL_SPEED_STANDARD)
    {
        /*
         * 100KHz
         *  PCLK1 = 80MHz
         *
         * TIMINGR = 0x10909CEC
         */

        //pI2CHandle->pI2Cx->TIMINGR = 0x10909CEC;
    	pI2CHandle->pI2Cx->TIMINGR = 0x0010061A;
    }
    else
    {
        /*
         * 400KHz
         * Assuming PCLK1 = 80MHz
         *
         * TIMINGR = 0x00B03FDB
         */

        pI2CHandle->pI2Cx->TIMINGR = 0x00B03FDB;
    }


    /*------------------------------------------------------*/
    /*  Configure Own Address                             */
    /*------------------------------------------------------*/

    pI2CHandle->pI2Cx->OAR1 = 0;

    pI2CHandle->pI2Cx->OAR1 |= (pI2CHandle->I2C_Config.I2C_Device_Address << 1);

    /* Enable Own Address */

    pI2CHandle->pI2Cx->OAR1 |= (1 << 15);


    /*------------------------------------------------------*/
    /*  ACK Configuration                                 */
    /*------------------------------------------------------*/

    if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
    {
        pI2CHandle->pI2Cx->CR2 &= ~(1 << 15);     // NACK = 0
    }
    else
    {
        pI2CHandle->pI2Cx->CR2 |= (1 << 15);      // NACK = 1
    }


    /*------------------------------------------------------*/
    /*  Enable Peripheral                                 */
    /*------------------------------------------------------*/

    pI2CHandle->pI2Cx->CR1 |= (1 << 0);           // PE = 1
}

void I2C_Deinit(I2C_RegDef_t *pI2Cx)
{
	if(pI2Cx == I2C1)
	{
		I2C1_REG_RESET();
	}
	else if(pI2Cx == I2C2)
	{
		I2C2_REG_RESET();
	}
	else if(pI2Cx == I2C3)
	{
		I2C3_REG_RESET();
	}
}

void I2C_IRQ_ITConfig(uint8_t IRQNumber, uint8_t enable)
{
	if(enable == ENABLE)
	{
		if(IRQNumber <=  31)
		{
			NVIC_ISER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber > 31 && IRQNumber < 64)
		{
			NVIC_ISER1 |= (1 << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96)
		{
			NVIC_ISER2 |= (1 << (IRQNumber % 64));
		}
	}
	else
	{
		if(IRQNumber <=  31)
		{
			NVIC_ICER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber > 31 && IRQNumber < 64)
		{
			NVIC_ICER1 |= (1 << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96)
		{
			NVIC_ICER2 |= (1 << (IRQNumber % 64));
		}
	}
}

void I2C_IRQ_Priority_Config(uint8_t IRQNumber, uint8_t IRQPriority)
{
	NVIC_PR_BASEADDR[IRQNumber] = (IRQPriority << (8 - NO_PR_BITS_IMPLEMENTED));
}

uint8_t I2C_GetFlag_Status(I2C_RegDef_t *pI2Cx, uint32_t Flag)
{
    if (pI2Cx->ISR & Flag)
    {
        return 1;
    }
    return 0;
}

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxData, uint32_t len, uint8_t slaveAddress, uint8_t RepeatStart)
{
    /* Wait until bus is free */
    while(I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_BUSY));

    /* Configure CR2 */
    pI2CHandle->pI2Cx->CR2 = 0;

    /* Slave address */
    pI2CHandle->pI2Cx->CR2 |= (slaveAddress << 1);

    /* Number of bytes */
    pI2CHandle->pI2Cx->CR2 |= (len << 16);

    /* Write Transfer */
    pI2CHandle->pI2Cx->CR2 &= ~(1 << 10);

    /* AUTOEND */
    if(RepeatStart == DISABLE)
    {
        pI2CHandle->pI2Cx->CR2 |= (1 << 25);
    }
    else
    {
        pI2CHandle->pI2Cx->CR2 &= ~(1 << 25);
    }

    /* Generate START */
    pI2CHandle->pI2Cx->CR2 |= (1 << 13);

    while(len)
    {
        /* Wait until TXDR is empty */
        while(!I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_TXIS))
        {
            /* Slave NACK */
            if(I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_NACKF))
            {
                pI2CHandle->pI2Cx->ICR |= (1 << 4);   // NACKCF
                return;
            }
        }

        /* Send one byte */
        pI2CHandle->pI2Cx->TXDR = *pTxData;

        pTxData++;
        len--;
    }

    /* Wait for STOP only if AUTOEND enabled */
    if(RepeatStart == DISABLE)
    {
        while(!I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_STOPF));

        /* Clear STOP flag */
        pI2CHandle->pI2Cx->ICR |= (1 << 5);
    }
}

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxData, uint32_t len, uint8_t slaveAddress, uint8_t RepeatStart)
{
    /* Wait until bus is free */
    while(I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_BUSY));

    /* Configure CR2 */
    pI2CHandle->pI2Cx->CR2 = 0;

    /* Slave address */
    pI2CHandle->pI2Cx->CR2 |= (slaveAddress << 1);

    /* Number of bytes */
    pI2CHandle->pI2Cx->CR2 |= (len << 16);

    /* Read Transfer */
    pI2CHandle->pI2Cx->CR2 |= (1 << 10);

    /* AUTOEND */
    if(RepeatStart == DISABLE)
    {
        pI2CHandle->pI2Cx->CR2 |= (1 << 25);
    }
    else
    {
        pI2CHandle->pI2Cx->CR2 &= ~(1 << 25);
    }

    /* START */
    pI2CHandle->pI2Cx->CR2 |= (1 << 13);

    while(len)
    {
        while(!I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_RXNE))
        {
            /* Slave NACK */
            if(I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_NACKF))
            {
                pI2CHandle->pI2Cx->ICR |= (1 << 4);   // NACKCF
                return;
            }
        }

        *pRxData = (uint8_t)pI2CHandle->pI2Cx->RXDR;

        pRxData++;
        len--;
    }

    /* Wait for STOP only if AUTOEND enabled */
    if(RepeatStart == DISABLE)
    {
        while(!I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_STOPF));

        pI2CHandle->pI2Cx->ICR |= (1 << 5);
    }
}

uint8_t I2C_MasterSendData_IT(I2C_Handle_t *pI2CHandle, uint8_t *pTxData, uint32_t len, uint8_t slaveAddress, uint8_t RepeatStart)
{
    if(pI2CHandle->TxRxState != I2C_READY)
    {
        return pI2CHandle->TxRxState;
    }

    while(I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_BUSY));

    pI2CHandle->pTxData = pTxData;
    pI2CHandle->TxLen   = len;
    pI2CHandle->DevAddr = slaveAddress;
    pI2CHandle->Sr      = RepeatStart;
    pI2CHandle->TxRxState = I2C_BUSY_IN_TX;

    pI2CHandle->pI2Cx->CR2 = 0;

    pI2CHandle->pI2Cx->CR2 |= (slaveAddress << 1);
    pI2CHandle->pI2Cx->CR2 |= (len << 16);

    /* Write */
    pI2CHandle->pI2Cx->CR2 &= ~(1<<10);

    if(RepeatStart == DISABLE)
        pI2CHandle->pI2Cx->CR2 |= (1<<25);
    else
        pI2CHandle->pI2Cx->CR2 &= ~(1<<25);

    /* Enable interrupts */
    pI2CHandle->pI2Cx->CR1 |= (1<<1);     // TXIE
    pI2CHandle->pI2Cx->CR1 |= (1<<4);     // NACKIE
    pI2CHandle->pI2Cx->CR1 |= (1<<5);     // STOPIE
    pI2CHandle->pI2Cx->CR1 |= (1<<7);

    /* START */
    pI2CHandle->pI2Cx->CR2 |= (1<<13);

    return I2C_BUSY_IN_TX;
}

uint8_t I2C_MasterReceiveData_IT(I2C_Handle_t *pI2CHandle, uint8_t *pRxData, uint32_t len, uint8_t slaveAddress, uint8_t RepeatStart)
{
    uint8_t state = pI2CHandle->TxRxState;

    if(state != I2C_READY)
    {
        return state;
    }

    pI2CHandle->pRxData = pRxData;

    pI2CHandle->RxLen = len;

    pI2CHandle->DevAddr = slaveAddress;

    pI2CHandle->Sr = RepeatStart;

    pI2CHandle->TxRxState = I2C_BUSY_IN_RX;

    pI2CHandle->pI2Cx->CR2 = 0;

    pI2CHandle->pI2Cx->CR2 |= (slaveAddress << 1);

    pI2CHandle->pI2Cx->CR2 |= (len << 16);

    /* Read */

    pI2CHandle->pI2Cx->CR2 |= (1 << 10);

    if(RepeatStart == DISABLE)
    {
        pI2CHandle->pI2Cx->CR2 |= (1 << 25);
    }

    /* RX interrupt */

    pI2CHandle->pI2Cx->CR1 |= (1 << 2);

    /* STOP interrupt */

    pI2CHandle->pI2Cx->CR1 |= (1 << 5);

    /* NACK interrupt */

    pI2CHandle->pI2Cx->CR1 |= (1 << 4);

    pI2CHandle->pI2Cx->CR1 |= (1<<7);

    /* START */

    pI2CHandle->pI2Cx->CR2 |= (1 << 13);

    return I2C_BUSY_IN_RX;
}

void I2C_EV_IRQHandler(I2C_Handle_t *pI2CHandle)
{
    /* TXIS */

	if((pI2CHandle->pI2Cx->ISR & I2C_FLAG_TXIS) && (pI2CHandle->TxRxState == I2C_BUSY_IN_TX))
	{
	    if(pI2CHandle->TxLen)
	    {
	        pI2CHandle->pI2Cx->TXDR = *pI2CHandle->pTxData;

	        pI2CHandle->pTxData++;

	        pI2CHandle->TxLen--;
	    }
	}

    /* RXNE */

	if((pI2CHandle->pI2Cx->ISR & I2C_FLAG_RXNE) && (pI2CHandle->TxRxState == I2C_BUSY_IN_RX))
	{
	    if(pI2CHandle->RxLen)
	    {
	        *pI2CHandle->pRxData = pI2CHandle->pI2Cx->RXDR;

	        pI2CHandle->pRxData++;

	        pI2CHandle->RxLen--;
	    }
	}

    /* STOP */

	if(pI2CHandle->pI2Cx->ISR & I2C_FLAG_STOPF)
	{
	    pI2CHandle->pI2Cx->ICR |= (1<<5);

	    if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
	    {
	        I2C_CloseSendData(pI2CHandle);
	    }

	    else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
	    {
	        I2C_CloseReceiveData(pI2CHandle);
	    }
	}
}

void I2C_ER_IRQHandler(I2C_Handle_t *pI2CHandle)
{
    /*---------------- Bus Error ----------------*/
    if(pI2CHandle->pI2Cx->ISR & I2C_FLAG_BERR)
    {
        /* Clear Bus Error Flag */
        pI2CHandle->pI2Cx->ICR |= I2C_ICR_BERRCF;

        if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            I2C_CloseSendData(pI2CHandle);
        }
        else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {
            I2C_CloseReceiveData(pI2CHandle);
        }

        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_BERR);
    }

    /*---------------- Arbitration Lost ----------------*/
    if(pI2CHandle->pI2Cx->ISR & I2C_FLAG_ARLO)
    {
        /* Clear ARLO Flag */
        pI2CHandle->pI2Cx->ICR |= I2C_ICR_ARLOCF;

        if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            I2C_CloseSendData(pI2CHandle);
        }
        else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {
            I2C_CloseReceiveData(pI2CHandle);
        }

        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_ARLO);
    }

    /*---------------- NACK Received ----------------*/
    if(pI2CHandle->pI2Cx->ISR & I2C_FLAG_NACKF)
    {
        /* Clear NACK Flag */
        pI2CHandle->pI2Cx->ICR |= I2C_ICR_NACKCF;

        if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            I2C_CloseSendData(pI2CHandle);
        }
        else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {
            I2C_CloseReceiveData(pI2CHandle);
        }

        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_NACK);
    }

    /*---------------- Overrun ----------------*/
    if(pI2CHandle->pI2Cx->ISR & I2C_FLAG_OVR)
    {
        /* Clear OVR Flag */
        pI2CHandle->pI2Cx->ICR |= I2C_ICR_OVRCF;

        if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            I2C_CloseSendData(pI2CHandle);
        }
        else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {
            I2C_CloseReceiveData(pI2CHandle);
        }

        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_OVR);
    }

    /*---------------- Timeout ----------------*/
    if(pI2CHandle->pI2Cx->ISR & I2C_FLAG_TIMEOUT)
    {
        /* Clear TIMEOUT Flag */
        pI2CHandle->pI2Cx->ICR |= I2C_ICR_TIMOUTCF;

        if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            I2C_CloseSendData(pI2CHandle);
        }
        else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {
            I2C_CloseReceiveData(pI2CHandle);
        }

        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_TIMEOUT);
    }
}

void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
    /* Disable TX interrupt */
    pI2CHandle->pI2Cx->CR1 &= ~(1 << 1);      // TXIE

    /* Disable STOP interrupt */
    pI2CHandle->pI2Cx->CR1 &= ~(1 << 5);      // STOPIE

    /* Disable NACK interrupt */
    pI2CHandle->pI2Cx->CR1 &= ~(1 << 4);      // NACKIE

    /* Clear Handle members */
    pI2CHandle->pTxData = NULL;
    pI2CHandle->TxLen = 0;

    pI2CHandle->pRxData = NULL;
    pI2CHandle->RxLen = 0;

    pI2CHandle->DevAddr = 0;
    pI2CHandle->Sr = 0;

    /* Driver ready */
    pI2CHandle->TxRxState = I2C_READY;

    /* Notify application */
    I2C_ApplicationEventCallback(pI2CHandle, I2C_EVENT_TX_CMPLT);
}

void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
    /* Disable RX interrupt */
    pI2CHandle->pI2Cx->CR1 &= ~(1 << 2);      // RXIE

    /* Disable STOP interrupt */
    pI2CHandle->pI2Cx->CR1 &= ~(1 << 5);      // STOPIE

    /* Disable NACK interrupt */
    pI2CHandle->pI2Cx->CR1 &= ~(1 << 4);      // NACKIE

    /* Clear Handle members */
    pI2CHandle->pRxData = NULL;
    pI2CHandle->RxLen = 0;

    pI2CHandle->pTxData = NULL;
    pI2CHandle->TxLen = 0;

    pI2CHandle->DevAddr = 0;
    pI2CHandle->Sr = 0;

    /* Driver ready */
    pI2CHandle->TxRxState = I2C_READY;

    /* Notify application */
    I2C_ApplicationEventCallback(pI2CHandle, I2C_EVENT_RX_CMPLT);
}

__attribute__((weak)) void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t event)
{

}
