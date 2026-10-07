/*
 * stm32l476xx_uart_driver.c
 *
 *  Created on: 04-Aug-2026
 *      Author: Akshay
 */

#include <stm32l476xx.h>
#include <stm32l476xx_uart_driver.h>

void USART_PClk_Control(USART_RegDef_t *pUSARTx, uint8_t enable)
{
	if(enable == ENABLE)
	{
		if(pUSARTx == USART1)
		{
			USART1_PCLK_EN();
		}
		else if(pUSARTx == USART2)
		{
			USART2_PCLK_EN();
		}
		else if(pUSARTx == USART3)
		{
			USART3_PCLK_EN();
		}
		else if(pUSARTx == UART4)
		{
			UART4_PCLK_EN();
		}
		else if(pUSARTx == UART5)
		{
			UART5_PCLK_EN();
		}
	}
	else
	{
		if(pUSARTx == USART1)
		{
			USART1_PCLK_DI();
		}
		else if(pUSARTx == USART2)
		{
			USART2_PCLK_DI();
		}
		else if(pUSARTx == USART3)
		{
			USART3_PCLK_DI();
		}
		else if(pUSARTx == UART4)
		{
			UART4_PCLK_DI();
		}
		else if(pUSARTx == UART5)
		{
			UART5_PCLK_DI();
		}
	}
}

void USART_Init(USART_Handle_t *pUSARTHandle)
{
    uint32_t tempreg = 0;

    /************************************************
     *              CR1 CONFIGURATION
     ***********************************************/

    /*----------- TX/RX Enable -----------*/

    if(pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_TX)
    {
        tempreg |= (1 << USART_CR1_TE);
    }
    else if(pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_RX)
    {
        tempreg |= (1 << USART_CR1_RE);
    }
    else if(pUSARTHandle->USART_Config.USART_Mode == USART_MODE_TX_RX)
    {
        tempreg |= (1 << USART_CR1_TE);
        tempreg |= (1 << USART_CR1_RE);
    }

    /*----------- Word Length -----------*/

    if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_8BITS)
    {
        /* M1=0 M0=0 */
    }
    else if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
    {
        tempreg |= (1 << USART_CR1_M0);
    }
    else if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_7BITS)
    {
        tempreg |= (1 << USART_CR1_M1);
    }

    /*----------- Parity -----------*/

    if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_EVEN)
    {
        tempreg |= (1 << USART_CR1_PCE);
    }
    else if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_ODD)
    {
        tempreg |= (1 << USART_CR1_PCE);
        tempreg |= (1 << USART_CR1_PS);
    }

    /*----------- Oversampling -----------*/

    if(pUSARTHandle->USART_Config.USART_OverSampling == USART_OVERSAMPLE_8)
    {
        tempreg |= (1 << USART_CR1_OVER8);
    }

    pUSARTHandle->pUSARTx->CR1 = tempreg;


    /************************************************
     *              CR2 CONFIGURATION
     ***********************************************/

    tempreg = 0;

    tempreg |= (pUSARTHandle->USART_Config.USART_NoOfStopBits << USART_CR2_STOP);

    pUSARTHandle->pUSARTx->CR2 = tempreg;


    /************************************************
     *              CR3 CONFIGURATION
     ***********************************************/

    tempreg = 0;

    if(pUSARTHandle->USART_Config.USART_HW_FlowControl == USART_HW_FLOW_CTRL_CTS)
    {
        tempreg |= (1 << USART_CR3_CTSE);
    }
    else if(pUSARTHandle->USART_Config.USART_HW_FlowControl == USART_HW_FLOW_CTRL_RTS)
    {
        tempreg |= (1 << USART_CR3_RTSE);
    }
    else if(pUSARTHandle->USART_Config.USART_HW_FlowControl == USART_HW_FLOW_CTRL_CTS_RTS)
    {
        tempreg |= (1 << USART_CR3_CTSE);
        tempreg |= (1 << USART_CR3_RTSE);
    }

    pUSARTHandle->pUSARTx->CR3 = tempreg;


    /************************************************
     *              BAUD RATE
     ***********************************************/

    USART_SetBaudRate(pUSARTHandle->pUSARTx,  pUSARTHandle->USART_Config.USART_BaudRate);


    /************************************************
     *              USART ENABLE
     ***********************************************/

    pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_UE);
}

uint32_t RCC_GetSYSCLKValue(void)
{
    uint32_t clk_src;

    clk_src = (RCC->CFGR >> 2) & 0x3;

    switch(clk_src)
    {
        case 0:     /* MSI */
            return 4000000U;      /* Assume default MSI = 4 MHz */

        case 1:     /* HSI16 */
            return 16000000U;

        case 2:     /* HSE */
            return 8000000U;      /* Change if your crystal differs */

        case 3:     /* PLL */
            /* Add PLL calculation later */
            return 80000000U;     /* Example only */

        default:
            return 4000000U;
    }
}

uint32_t RCC_GetPCLK1Value(void)
{
    uint32_t pclk;
    uint32_t ahb_prescaler;
    uint32_t apb1_prescaler;

    static const uint16_t AHBPrescalerTable[16] =
    {
        1,1,1,1,1,1,1,1,
        2,4,8,16,64,128,256,512
    };

    static const uint8_t APBPrescalerTable[8] =
    {
        1,1,1,1,2,4,8,16
    };

    pclk = RCC_GetSYSCLKValue();

    ahb_prescaler =
        AHBPrescalerTable[(RCC->CFGR >> 4) & 0xF];

    apb1_prescaler =
        APBPrescalerTable[(RCC->CFGR >> 8) & 0x7];

    return pclk / ahb_prescaler / apb1_prescaler;
}

uint32_t RCC_GetPCLK2Value(void)
{
    uint32_t pclk;
    uint32_t ahb_prescaler;
    uint32_t apb2_prescaler;

    static const uint16_t AHBPrescalerTable[16] =
    {
        1,1,1,1,1,1,1,1,
        2,4,8,16,64,128,256,512
    };

    static const uint8_t APBPrescalerTable[8] =
    {
        1,1,1,1,2,4,8,16
    };

    pclk = RCC_GetSYSCLKValue();

    ahb_prescaler =
        AHBPrescalerTable[(RCC->CFGR >> 4) & 0xF];

    apb2_prescaler =
        APBPrescalerTable[(RCC->CFGR >> 11) & 0x7];

    return pclk / ahb_prescaler / apb2_prescaler;
}

uint32_t USART_GetPCLKValue(USART_RegDef_t *pUSARTx)
{
    if(pUSARTx == USART1)
    {
        return RCC_GetPCLK2Value();
    }
    else if((pUSARTx == USART2) ||
            (pUSARTx == USART3) ||
            (pUSARTx == UART4)  ||
            (pUSARTx == UART5))
    {
        return RCC_GetPCLK1Value();
    }

    return 0;
}

void USART_SetBaudRate(USART_RegDef_t *pUSARTx,uint32_t BaudRate)
{
    uint32_t PCLK;
    uint32_t USARTDIV;

    PCLK = USART_GetPCLKValue(pUSARTx);

    USARTDIV = (PCLK + (BaudRate/2U))/BaudRate;

    pUSARTx->BRR = USARTDIV;
}

void USART_Deinit(USART_RegDef_t *pUSARTx)
{
	if(pUSARTx == USART1)
	{
		USART1_REG_RESET();
	}
	else if(pUSARTx == USART2)
	{
		USART2_REG_RESET();
	}
	else if(pUSARTx == USART3)
	{
		USART3_REG_RESET();
	}
	else if(pUSARTx == UART4)
	{
		UART4_REG_RESET();
	}
	else if(pUSARTx == UART5)
	{
		UART5_REG_RESET();
	}
}

void USART_IRQ_ITConfig(uint8_t IRQNumber, uint8_t enable)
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

void USART_IRQ_Priority_Config(uint8_t IRQNumber, uint8_t IRQPriority)
{
	NVIC_PR_BASEADDR[IRQNumber] = (IRQPriority << (8 - NO_PR_BITS_IMPLEMENTED));
}

void USART_Peripheral_Control(USART_RegDef_t *pUSARTx, uint8_t enable)
{
    if(enable == ENABLE)
    {
        pUSARTx->CR1 |= (1 << USART_CR1_UE);
    }
    else
    {
        pUSARTx->CR1 &= ~(1 << USART_CR1_UE);
    }
}

uint8_t USART_GetFlag_Status(USART_RegDef_t *pUSARTx, uint32_t FlagNum)
{
    if(pUSARTx->ISR & FlagNum)
    {
        return 1;
    }

    return 0;
}

void USART_SendData(USART_RegDef_t *pUSARTx, uint8_t *pTxData, uint32_t Len)
{
    while(Len > 0)
    {
        while(!USART_GetFlag_Status(pUSARTx, USART_TXE_FLAG));

        pUSARTx->TDR = *pTxData;

        pTxData++;
        Len--;
    }

    while(!USART_GetFlag_Status(pUSARTx, USART_TC_FLAG));
}

void USART_ReceiveData(USART_RegDef_t *pUSARTx, uint8_t *pRxData, uint32_t Len)
{
    while(Len > 0)
    {
        while(!USART_GetFlag_Status(pUSARTx, USART_RXNE_FLAG));

        *pRxData = (uint8_t)pUSARTx->RDR;

        pRxData++;
        Len--;
    }
}
