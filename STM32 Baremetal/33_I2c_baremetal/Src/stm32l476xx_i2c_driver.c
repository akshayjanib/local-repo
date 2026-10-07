/*
 * stm32l476xx_i2c_driver.c
 *
 *  Created on: 03-Aug-2026
 *      Author: Akshay
 */

#include "stm32l476xx_i2c_driver.h"

#define I2C_TIMEOUT        100000U

/*--------------------------------------------------------*/
/*              Private Helper Functions                  */
/*--------------------------------------------------------*/

static uint8_t I2C_WaitForFlagSet(I2C_RegDef_t *pI2Cx, uint32_t Flag)
{
    uint32_t timeout = I2C_TIMEOUT;

    while(!(pI2Cx->ISR & Flag))
    {
        /* Slave did not acknowledge */
        if(pI2Cx->ISR & I2C_FLAG_NACKF)
        {
            pI2Cx->ICR |= (1 << 4);      /* Clear NACK */
            return 0;
        }

        if(--timeout == 0)
        {
            return 0;
        }
    }

    return 1;
}

/*--------------------------------------------------------*/

void I2C_PClk_Control(I2C_RegDef_t *pI2Cx, uint8_t enable)
{
    if(enable == ENABLE)
    {
        if(pI2Cx == I2C1)
            I2C1_PCLK_EN();
        else if(pI2Cx == I2C2)
            I2C2_PCLK_EN();
        else if(pI2Cx == I2C3)
            I2C3_PCLK_EN();
    }
    else
    {
        if(pI2Cx == I2C1)
            I2C1_PCLK_DI();
        else if(pI2Cx == I2C2)
            I2C2_PCLK_DI();
        else if(pI2Cx == I2C3)
            I2C3_PCLK_DI();
    }
}

/*--------------------------------------------------------*/

void I2C_Peripheral_Control(I2C_RegDef_t *pI2Cx, uint8_t enable)
{
    if(enable == ENABLE)
        pI2Cx->CR1 |= (1 << 0);
    else
        pI2Cx->CR1 &= ~(1 << 0);
}

/*--------------------------------------------------------*/

void I2C_Init(I2C_Handle_t *pI2CHandle)
{
    /* Disable peripheral before configuration */
    I2C_Peripheral_Control(pI2CHandle->pI2Cx, DISABLE);

    /* Timing */

    if(pI2CHandle->I2C_Config.I2C_SCLSpeed == I2C_SCL_SPEED_STANDARD)
    {
        /* PCLK1 = 80MHz, 100kHz */
        pI2CHandle->pI2Cx->TIMINGR = 0x10909CEC;
    }
    else
    {
        /* PCLK1 = 80MHz, 400kHz */
        pI2CHandle->pI2Cx->TIMINGR = 0x00B03FDB;
    }

    /* Own Address */

    pI2CHandle->pI2Cx->OAR1 = 0;

    pI2CHandle->pI2Cx->OAR1 |=
            (pI2CHandle->I2C_Config.I2C_Device_Address << 1);

    pI2CHandle->pI2Cx->OAR1 |= (1 << 15);

    /* ACK */

    if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
        pI2CHandle->pI2Cx->CR2 &= ~(1 << 15);
    else
        pI2CHandle->pI2Cx->CR2 |= (1 << 15);

    I2C_Peripheral_Control(pI2CHandle->pI2Cx, ENABLE);
}

/*--------------------------------------------------------*/

void I2C_Deinit(I2C_RegDef_t *pI2Cx)
{
    if(pI2Cx == I2C1)
        I2C1_REG_RESET();
    else if(pI2Cx == I2C2)
        I2C2_REG_RESET();
    else if(pI2Cx == I2C3)
        I2C3_REG_RESET();
}

/*--------------------------------------------------------*/

void I2C_IRQ_ITConfig(uint8_t IRQNumber, uint8_t enable)
{
    if(enable == ENABLE)
    {
        if(IRQNumber <= 31)
            NVIC_ISER0 |= (1 << IRQNumber);
        else if(IRQNumber < 64)
            NVIC_ISER1 |= (1 << (IRQNumber % 32));
        else if(IRQNumber < 96)
            NVIC_ISER2 |= (1 << (IRQNumber % 64));
    }
    else
    {
        if(IRQNumber <= 31)
            NVIC_ICER0 |= (1 << IRQNumber);
        else if(IRQNumber < 64)
            NVIC_ICER1 |= (1 << (IRQNumber % 32));
        else if(IRQNumber < 96)
            NVIC_ICER2 |= (1 << (IRQNumber % 64));
    }
}

/*--------------------------------------------------------*/

void I2C_IRQ_Priority_Config(uint8_t IRQNumber, uint8_t IRQPriority)
{
    NVIC_PR_BASEADDR[IRQNumber] =
            (IRQPriority << (8 - NO_PR_BITS_IMPLEMENTED));
}

/*--------------------------------------------------------*/

uint8_t I2C_GetFlag_Status(I2C_RegDef_t *pI2Cx, uint32_t Flag)
{
    return ((pI2Cx->ISR & Flag) ? 1 : 0);
}

/*--------------------------------------------------------*/

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,
                        uint8_t *pTxData,
                        uint32_t len,
                        uint8_t slaveAddress)
{
    uint32_t timeout = I2C_TIMEOUT;

    /* Wait until bus is free */

    while(I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_BUSY))
    {
        if(--timeout == 0)
            return;
    }

    /* Clear previous STOP/NACK */

    pI2CHandle->pI2Cx->ICR |= (1 << 5);
    pI2CHandle->pI2Cx->ICR |= (1 << 4);

    /* Clear SADD, NBYTES, RD_WRN, AUTOEND */

    pI2CHandle->pI2Cx->CR2 &= ~(
            (0x3FF << 0) |
            (0xFF << 16) |
            (1 << 10) |
            (1 << 25));

    /* Configure transfer */

    pI2CHandle->pI2Cx->CR2 |= (slaveAddress << 1);

    pI2CHandle->pI2Cx->CR2 |= (len << 16);

    pI2CHandle->pI2Cx->CR2 |= (1 << 25);

    /* START */

    pI2CHandle->pI2Cx->CR2 |= (1 << 13);

    while(len)
    {
        if(!I2C_WaitForFlagSet(pI2CHandle->pI2Cx, I2C_FLAG_TXIS))
            return;

        pI2CHandle->pI2Cx->TXDR = *pTxData++;

        len--;
    }

    if(!I2C_WaitForFlagSet(pI2CHandle->pI2Cx, I2C_FLAG_STOPF))
        return;

    pI2CHandle->pI2Cx->ICR |= (1 << 5);
}

/*--------------------------------------------------------*/

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,
                           uint8_t *pRxData,
                           uint32_t len,
                           uint8_t slaveAddress)
{
    uint32_t timeout = I2C_TIMEOUT;

    while(I2C_GetFlag_Status(pI2CHandle->pI2Cx, I2C_FLAG_BUSY))
    {
        if(--timeout == 0)
            return;
    }

    pI2CHandle->pI2Cx->ICR |= (1 << 5);
    pI2CHandle->pI2Cx->ICR |= (1 << 4);

    pI2CHandle->pI2Cx->CR2 &= ~(
            (0x3FF << 0) |
            (0xFF << 16) |
            (1 << 10) |
            (1 << 25));

    pI2CHandle->pI2Cx->CR2 |= (slaveAddress << 1);

    pI2CHandle->pI2Cx->CR2 |= (len << 16);

    pI2CHandle->pI2Cx->CR2 |= (1 << 10);

    pI2CHandle->pI2Cx->CR2 |= (1 << 25);

    pI2CHandle->pI2Cx->CR2 |= (1 << 13);

    while(len)
    {
        if(!I2C_WaitForFlagSet(pI2CHandle->pI2Cx, I2C_FLAG_RXNE))
            return;

        *pRxData++ = (uint8_t)pI2CHandle->pI2Cx->RXDR;

        len--;
    }

    if(!I2C_WaitForFlagSet(pI2CHandle->pI2Cx, I2C_FLAG_STOPF))
        return;

    pI2CHandle->pI2Cx->ICR |= (1 << 5);
}
