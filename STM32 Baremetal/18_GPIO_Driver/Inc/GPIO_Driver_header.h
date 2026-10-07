/*
 * GPIO_Driver_header.h
 *
 *  Created on: Jul 17, 2026
 *      Author: Akshay
 */

#ifndef INC_GPIO_DRIVER_HEADER_H_
#define INC_GPIO_DRIVER_HEADER_H_

#include<stdint.h>

#define __vo volatile


//Memories

#define FLASH_BASEADDR			(0x08000000U)
#define SRAM1_BASEADDR			(0x20000000U)   //96 Kbytes
#define SRAM2_BASEADDR			(0x20040000U)   //32 Kbytes
#define ROM_BASEADDR			(0x1FFF0000U)   //28 kbytes
#define SRAM					SRAM1_BASEADDR


//Buse Peripheral base addresses

#define PERIPH_BASEADDR			(0x40000000U)
#define APB1_PERIPH_BASEADDR	PERIPH_BASEADDR
#define APB2_PERIPH_BASEADDR	(0x40010000U)
#define AHB1_PERIPH_BASEADDR	(0x40020000U)
#define AHB2_PERIPH_BASEADDR	(0x48000000U)

//Base Address of peripherals hanging on APB1 bus

#define SPI2_BASEADDR			(APB1_PERIPH_BASEADDR + 0x3800)
#define SPI3_BASEADDR			(APB1_PERIPH_BASEADDR + 0x3C00)

#define USART2_BASEADDR			(APB1_PERIPH_BASEADDR + 0x4400)
#define USART3_BASEADDR			(APB1_PERIPH_BASEADDR + 0x4800)
#define UART4_BASEADDR			(APB1_PERIPH_BASEADDR + 0x4C00)
#define UART5_BASEADDR			(APB1_PERIPH_BASEADDR + 0x5000)

#define I2C1_BASEADDR			(APB1_PERIPH_BASEADDR + 0x5400)
#define I2C2_BASEADDR			(APB1_PERIPH_BASEADDR + 0x5800)
#define I2C3_BASEADDR			(APB1_PERIPH_BASEADDR + 0x5C00)


//Base Address of peripherals hanging on APB2 bus

#define SYSCFG_BASEADDR			(APB2_PERIPH_BASEADDR + 0x0000)
#define EXTI_BASEADDR			(APB2_PERIPH_BASEADDR + 0x0400)
#define SPI1_BASEADDR			(APB2_PERIPH_BASEADDR + 0x3000)
#define USART1_BASEADDR			(APB2_PERIPH_BASEADDR + 0x3800)

//Base Address of peripherals hanging on AHB1 bus

#define RCC_BASEADDR			(AHB1_PERIPH_BASEADDR + 0x1000)


//Base Address of peripherals hanging on AHB2 bus

#define GPIOA_BASEADDR			(AHB2_PERIPH_BASEADDR+ 0x0000)
#define GPIOB_BASEADDR			(AHB2_PERIPH_BASEADDR+ 0x0400)
#define GPIOC_BASEADDR			(AHB2_PERIPH_BASEADDR+ 0x0800)
#define GPIOD_BASEADDR			(AHB2_PERIPH_BASEADDR+ 0x0C00)
#define GPIOE_BASEADDR			(AHB2_PERIPH_BASEADDR+ 0x1000)
#define GPIOF_BASEADDR			(AHB2_PERIPH_BASEADDR+ 0x1400)
#define GPIOG_BASEADDR			(AHB2_PERIPH_BASEADDR+ 0x1800)
#define GPIOH_BASEADDR			(AHB2_PERIPH_BASEADDR+ 0x1C00)



//Peripheral register structures

typedef struct {
	__vo uint32_t MODER;
	__vo uint32_t OTYPER;
	__vo uint32_t OSPEEDR;
	__vo uint32_t PUPDR;
	__vo uint32_t IDR;
	__vo uint32_t ODR;
	__vo uint32_t BSRR;
	__vo uint32_t LCKR;
	__vo uint32_t AFR[2];
	__vo uint32_t BRR;
	__vo uint32_t ASCR;
}GPIO_RegDef_t;


typedef struct {
	__vo uint32_t CR;
	__vo uint32_t ICSCR;
	__vo uint32_t CFGR;
	__vo uint32_t PLL_CFGR;
	__vo uint32_t PLLSAI1_CFGR;
	__vo uint32_t PLLSAI2_CFGR;
	__vo uint32_t CIER;
	__vo uint32_t CIFR;
	__vo uint32_t CICR;
	__vo uint32_t RESERVED1;
	__vo uint32_t AHB1RSTR;
	__vo uint32_t AHB2RSTR;
	__vo uint32_t AHB3RSTR;
	__vo uint32_t RESERVED2;
	__vo uint32_t APB1RSTR1;
	__vo uint32_t APB1RSTR2;
	__vo uint32_t APB2RSTR;
	__vo uint32_t RESERVED3;
	__vo uint32_t AHB1ENR;
	__vo uint32_t AHB2ENR;
	__vo uint32_t AHB3ENR;
	__vo uint32_t RESERVED4;
	__vo uint32_t APB1ENR1;
	__vo uint32_t APB1ENR2;
	__vo uint32_t APB2ENR;
	__vo uint32_t RESERVED5;
	__vo uint32_t AHB1SMENR;
	__vo uint32_t AHB2SMENR;
	__vo uint32_t AHB3SMENR;
	__vo uint32_t RESERVED6;
	__vo uint32_t APB1SMENR1;
	__vo uint32_t APB1SMENR2;
	__vo uint32_t APB2SMENR;
	__vo uint32_t RESERVED7;
	__vo uint32_t CCIPR;
	__vo uint32_t BDCR;
	__vo uint32_t CSR;
	__vo uint32_t CRRCR;
	__vo uint32_t CCIPR2;
}RCC_RegDef_t;


// peripherals definition
#define GPIOA					((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB					((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC					((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD					((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE					((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOF					((GPIO_RegDef_t*)GPIOF_BASEADDR)
#define GPIOG					((GPIO_RegDef_t*)GPIOG_BASEADDR)
#define GPIOH					((GPIO_RegDef_t*)GPIOH_BASEADDR)

#define RCC						((RCC_RegDef_t*)RCC_BASEADDR)



//Clock Enable macros for peripherals for GPIO

#define GPIOA_PCLK_EN()			(RCC->AHB2ENR |= (1<<0))
#define GPIOB_PCLK_EN()			(RCC->AHB2ENR |= (1<<1))
#define GPIOC_PCLK_EN()			(RCC->AHB2ENR |= (1<<2))
#define GPIOD_PCLK_EN()			(RCC->AHB2ENR |= (1<<3))
#define GPIOE_PCLK_EN()			(RCC->AHB2ENR |= (1<<4))
#define GPIOF_PCLK_EN()			(RCC->AHB2ENR |= (1<<5))
#define GPIOG_PCLK_EN()			(RCC->AHB2ENR |= (1<<6))
#define GPIOH_PCLK_EN()			(RCC->AHB2ENR |= (1<<7))

//Clock Enable macros for peripherals for SYSCFG

#define SYSCFG_PCLK_EN()			(RCC->APB2ENR |= (1<<0))

//Clock Enable macros for peripherals for SPI
#define SPI1_PCLK_EN()				(RCC->APB2ENR |= (1<<12))
#define SPI2_PCLK_EN()				(RCC->APB1ENR1 |= (1<<14))
#define SPI3_PCLK_EN()				(RCC->APB1ENR1 |= (1<<15))

//Clock Enable macros for peripherals for UART
#define USART1_PCLK_EN()			(RCC->APB2ENR |= (1<<14))
#define USART2_PCLK_EN()			(RCC->APB1ENR1 |= (1<<17))
#define USART3_PCLK_EN()			(RCC->APB1ENR1 |= (1<<18))
#define UART4_PCLK_EN()				(RCC->APB1ENR1 |= (1<<19))
#define UART5_PCLK_EN()				(RCC->APB1ENR1 |= (1<<20))


//Clock Enable macros for peripherals for I2C
#define I2C1_PCLK_EN()				(RCC->APB1ENR1 |= (1<<21))
#define I2C2_PCLK_EN()				(RCC->APB1ENR1 |= (1<<22))
#define I2C3_PCLK_EN()				(RCC->APB1ENR1 |= (1<<23))


//Clock Disable macros for peripherals for GPIO

#define GPIOA_PCLK_DI()			(RCC->AHB2ENR &= ~(1<<0))
#define GPIOB_PCLK_DI()			(RCC->AHB2ENR &= ~(1<<1))
#define GPIOC_PCLK_DI()			(RCC->AHB2ENR &= ~(1<<2))
#define GPIOD_PCLK_DI()			(RCC->AHB2ENR &= ~(1<<3))
#define GPIOE_PCLK_DI()			(RCC->AHB2ENR &= ~(1<<4))
#define GPIOF_PCLK_DI()			(RCC->AHB2ENR &= ~(1<<5))
#define GPIOG_PCLK_DI()			(RCC->AHB2ENR &= ~(1<<6))
#define GPIOH_PCLK_DI()			(RCC->AHB2ENR &= ~(1<<7))


// Macros to reset GPIOx peripherals

#define GPIOA_REG_RESET()		do{RCC->AHB2RSTR |= (1<<0); RCC->AHB2RSTR &= ~(1<<0);}while(0)
#define GPIOB_REG_RESET()		do{RCC->AHB2RSTR |= (1<<1); RCC->AHB2RSTR &= ~(1<<1);}while(0)
#define GPIOC_REG_RESET()		do{RCC->AHB2RSTR |= (1<<2); RCC->AHB2RSTR &= ~(1<<2);}while(0)
#define GPIOD_REG_RESET()		do{RCC->AHB2RSTR |= (1<<3); RCC->AHB2RSTR &= ~(1<<3);}while(0)
#define GPIOE_REG_RESET()		do{RCC->AHB2RSTR |= (1<<4); RCC->AHB2RSTR &= ~(1<<4);}while(0)
#define GPIOF_REG_RESET()		do{RCC->AHB2RSTR |= (1<<5); RCC->AHB2RSTR &= ~(1<<5);}while(0)
#define GPIOG_REG_RESET()		do{RCC->AHB2RSTR |= (1<<6); RCC->AHB2RSTR &= ~(1<<6);}while(0)
#define GPIOH_REG_RESET()		do{RCC->AHB2RSTR |= (1<<7); RCC->AHB2RSTR &= ~(1<<7);}while(0)

//Clock Disable macros for peripherals for SYSCFG

#define SYSCFG_PCLK_DI()			(RCC->APB2ENR &= ~(1<<0))

//Clock Disable macros for peripherals for SPI
#define SPI1_PCLK_DI()				(RCC->APB2ENR &= ~(1<<12))
#define SPI2_PCLK_DI()				(RCC->APB1ENR1 &= ~(1<<14))
#define SPI3_PCLK_DI()				(RCC->APB1ENR1 &= ~(1<<15))

//Clock Disable macros for peripherals for UART
#define USART1_PCLK_DI()			(RCC->APB2ENR &= ~(1<<14))
#define USART2_PCLK_DI()			(RCC->APB1ENR1 &= ~(1<<17))
#define USART3_PCLK_DI()			(RCC->APB1ENR1 &= ~(1<<18))
#define UART4_PCLK_DI()				(RCC->APB1ENR1 &= ~(1<<19))
#define UART5_PCLK_DI()				(RCC->APB1ENR1 &= ~(1<<20))


//Clock Disable macros for peripherals for I2C
#define I2C1_PCLK_DI()				(RCC->APB1ENR1 &= ~(1<<21))
#define I2C2_PCLK_DI()				(RCC->APB1ENR1 &= ~(1<<22))
#define I2C3_PCLK_DI()				(RCC->APB1ENR1 &= ~(1<<23))



/********************************* General pupose TIM2 and TIM3 TIMER MODULE ****************************************/

#define TIM2_BASEADDR				(APB1_PERIPH_BASEADDR + 0x0000)
#define TIM3_BASEADDR				(APB1_PERIPH_BASEADDR + 0x0400)

typedef struct{
	__vo uint32_t CR1;
	__vo uint32_t CR2;
	__vo uint32_t SMCR;
	__vo uint32_t DIER;
	__vo uint32_t SR;
	__vo uint32_t EGR;
	__vo uint32_t CCMR1;
	__vo uint32_t CCMR2;
	__vo uint32_t CCER;
	__vo uint32_t CNT;
	__vo uint32_t PSC;
	__vo uint32_t ARR;
	__vo uint32_t RESERVED1;
	__vo uint32_t CCR1;
	__vo uint32_t CCR2;
	__vo uint32_t CCR3;
	__vo uint32_t CCR4;
	__vo uint32_t RESERVED2;
	__vo uint32_t DCR;
	__vo uint32_t OR1;
	__vo uint32_t RESERVED3[3];
	__vo uint32_t OR2;
}TIM_RegDef_t;

#define TIM2_PCLK_EN()				(RCC->APB1ENR1 |= (1<<0))
#define TIM3_PCLK_EN()				(RCC->APB1ENR1 1= (1<<1))

#define TIM2_REG_RESET()			do{(RCC->APB1RSTR1 |= (1<<0)); (RCC->APB1RSTR1 &= ~(1<<0));}while(0)
#define TIM3_REG_RESET()			do{(RCC->APB1RSTR1 |= (1<<1)); (RCC->APB1RSTR1 &= ~(1<<1));}while(0)

#define TIM2    					((TIM_RegDef_t*)TIM2_BASEADDR)

/**************************************************************************************/


//generic Macro's
#define ENABLE						1
#define DISABLE						0
#define SET							ENABLE
#define RESET						DISABLE

#endif /* INC_GPIO_DRIVER_HEADER_H_ */
