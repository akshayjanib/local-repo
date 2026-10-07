/*
 * stm32l476xx_gpio_driver.c
 *
 *  Created on: 03-Aug-2026
 *      Author: Akshay
 */

#include <stm32l476xx.h>
#include <stm32l476xx_gpio_driver.h>

void GPIO_PClk_Control(GPIO_RegDef_t *pGPIOx, uint8_t enable)
{
	if(enable == ENABLE)
	{
		if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_EN();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_EN();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_EN();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_EN();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_EN();
		}
		else if(pGPIOx == GPIOF)
		{
			GPIOF_PCLK_EN();
		}
		else if(pGPIOx == GPIOG)
		{
			GPIOG_PCLK_EN();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_EN();
		}
	}
	else
	{
		if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_DI();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_DI();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_DI();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_DI();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_DI();
		}
		else if(pGPIOx == GPIOF)
		{
			GPIOF_PCLK_DI();
		}
		else if(pGPIOx == GPIOG)
		{
			GPIOG_PCLK_DI();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_DI();
		}
	}
}

void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
    uint32_t temp = 0;

    /*------------------------------------------------------
     * 1. Configure GPIO Pin Mode
     *-----------------------------------------------------*/
    if(pGPIOHandle->GPIO_PinConfig_t.GPIO_PinMode <= GPIO_ANALOG_MODE)
    {
        temp = pGPIOHandle->GPIO_PinConfig_t.GPIO_PinMode << (2 * pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);

        pGPIOHandle->pGPIOx->MODER &= ~(0x03 << (2 * pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber));

        pGPIOHandle->pGPIOx->MODER |= temp;
    }
    else
    {
    	pGPIOHandle->pGPIOx->MODER &=
    	        ~(0x03 << (2 * pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber));
        if(pGPIOHandle->GPIO_PinConfig_t.GPIO_PinMode == GPIO_MODE_IT_FT)
        {
            EXTI->FTSR1 |= (1 << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
            EXTI->RTSR1 &= ~(1 << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
        }
        else if(pGPIOHandle->GPIO_PinConfig_t.GPIO_PinMode == GPIO_MODE_IT_RT)
        {
            EXTI->FTSR1 &= ~(1 << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
            EXTI->RTSR1 |= (1 << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
        }
        else if(pGPIOHandle->GPIO_PinConfig_t.GPIO_PinMode == GPIO_MODE_IT_FRT)
        {
            EXTI->FTSR1 |= (1 << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
            EXTI->RTSR1 |= (1 << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
        }

        uint8_t temp1 = pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber / 4;
        uint8_t temp2 = pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber % 4;

        uint8_t portcode = GPIO_BASE_ADDR_TO_CODE(pGPIOHandle->pGPIOx);

        SYSCFG_PCLK_EN();

        SYSCFG->EXTICR[temp1] &= ~(0xF << (temp2 * 4));
        SYSCFG->EXTICR[temp1] |= (portcode << (temp2 * 4));

        EXTI->IMR1 |= (1 << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
    }

    /*------------------------------------------------------
     * 2. Configure Output Speed
     *-----------------------------------------------------*/
    temp = 0;

    temp = pGPIOHandle->GPIO_PinConfig_t.GPIO_PinSpeed << (2 * pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);

    pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x03 << (2 * pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber));

    pGPIOHandle->pGPIOx->OSPEEDR |= temp;

    /*------------------------------------------------------
     * 3. Configure Pull-up / Pull-down
     *-----------------------------------------------------*/
    temp = 0;

    temp = pGPIOHandle->GPIO_PinConfig_t.GPIO_PinPuPdControl << (2 * pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);

    pGPIOHandle->pGPIOx->PUPDR &= ~(0x03 << (2 * pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber));

    pGPIOHandle->pGPIOx->PUPDR |= temp;

    /*------------------------------------------------------
     * 4. Configure Output Type
     *-----------------------------------------------------*/
    temp = 0;

    temp = pGPIOHandle->GPIO_PinConfig_t.GPIO_PinOPType << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber;

    pGPIOHandle->pGPIOx->OTYPER &= ~(0x01 << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);

    pGPIOHandle->pGPIOx->OTYPER |= temp;

    /*------------------------------------------------------
     * 5. Configure Alternate Function
     *-----------------------------------------------------*/
    if(pGPIOHandle->GPIO_PinConfig_t.GPIO_PinMode == GPIO_ALTFUN_MODE)
    {
        if(pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber < 8)
        {
            temp = 0;

            temp = pGPIOHandle->GPIO_PinConfig_t.GPIO_PinAltFunMode << (4 * pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);

            pGPIOHandle->pGPIOx->AFRL &= ~(0x0F << (4 * pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber));

            pGPIOHandle->pGPIOx->AFRL |= temp;
        }
        else
        {
            temp = 0;

            temp = pGPIOHandle->GPIO_PinConfig_t.GPIO_PinAltFunMode << (4 * (pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber - 8));

            pGPIOHandle->pGPIOx->AFRH &= ~(0x0F << (4 * (pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber - 8)));

            pGPIOHandle->pGPIOx->AFRH |= temp;
        }
    }
}

void GPIO_Deinit(GPIO_RegDef_t *pGPIOx)
{
	if(pGPIOx == GPIOA)
	{
		GPIOA_REG_RESET();
	}
	else if(pGPIOx == GPIOB)
	{
		GPIOB_REG_RESET();
	}
	else if(pGPIOx == GPIOC)
	{
		GPIOC_REG_RESET();
	}
	else if(pGPIOx == GPIOD)
	{
		GPIOD_REG_RESET();
	}
	else if(pGPIOx == GPIOE)
	{
		GPIOE_REG_RESET();
	}
	else if(pGPIOx == GPIOF)
	{
		GPIOF_REG_RESET();
	}
	else if(pGPIOx == GPIOG)
	{
		GPIOG_REG_RESET();
	}
	else if(pGPIOx == GPIOH)
	{
		GPIOH_REG_RESET();
	}
}

uint8_t GPIO_Read_InputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	uint8_t value;
	value = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return value;
}

uint16_t GPIO_Read_InputPort(GPIO_RegDef_t *pGPIOx)
{
	uint16_t value;
	value = (uint16_t)(pGPIOx->IDR);
	return value;
}

void GPIO_Write_OutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t value)
{
	if(value == SET)
	{
		pGPIOx->ODR |= (1 << PinNumber);
	}
	else
	{
		pGPIOx->ODR &= ~(1 << PinNumber);
	}
}

void GPIO_Write_OutputPort(GPIO_RegDef_t *pGPIOx, uint8_t value)
{
	pGPIOx->ODR = value;
}

void GPIO_TogglePin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	pGPIOx->ODR ^= (1 << PinNumber);
}

void GPIO_IRQ_ITConfig(uint8_t IRQNumber, uint8_t enable)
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

void GPIO_IRQ_Priority_Config(uint8_t IRQNumber, uint8_t IRQPriority)
{
    NVIC_PR_BASEADDR[IRQNumber] = (IRQPriority << (8 - NO_PR_BITS_IMPLEMENTED));
}

void GPIO_IRQHandling(uint8_t PinNumber)
{
    if(EXTI->PR1 & (1 << PinNumber))
    {
        EXTI->PR1 |= (1 << PinNumber);
    }
}
