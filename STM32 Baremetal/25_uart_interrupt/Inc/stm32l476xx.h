/*
 * stm32l476xx.h
 *
 *  Created on: 31-Jul-2026
 *      Author: Charan M
 */

#ifndef STM32L476XX_H_
#define STM32L476XX_H_

#include <stdint.h>
#include <stddef.h>

/*******************************************************
 * Processor information registers
 */
#define NVIC_ISER0 (*(volatile uint32_t *)0xE000E100)
#define NVIC_ISER1 (*(volatile uint32_t *)0xE000E104)
#define NVIC_ISER2 (*(volatile uint32_t *)0xE000E108)

#define NVIC_ICER0 (*(volatile uint32_t *)0XE000E180)
#define NVIC_ICER1 (*(volatile uint32_t *)0XE000E184)
#define NVIC_ICER2 (*(volatile uint32_t *)0XE000E188)

#define NVIC_PR_BASEADDR ((volatile uint8_t *)0xE000E400)

#define NO_PR_BITS_IMPLEMENTED 4

#define IRQ_NO_EXTI0        6
#define IRQ_NO_EXTI1        7
#define IRQ_NO_EXTI2        8
#define IRQ_NO_EXTI3        9
#define IRQ_NO_EXTI4        10
#define IRQ_NO_EXTI9_5      23
#define IRQ_NO_EXTI15_10    40

#define NVIC_IRQ_PRI0  0
#define NVIC_IRQ_PRI1  1
#define NVIC_IRQ_PRI2  2
#define NVIC_IRQ_PRI3  3
#define NVIC_IRQ_PRI4  4
#define NVIC_IRQ_PRI15 15


#define IRQ_NO_SPI1         35
#define IRQ_NO_SPI2         36
#define IRQ_NO_SPI3         51

#define USART1_IRQ_NUMBER   37
#define USART2_IRQ_NUMBER   38
#define USART3_IRQ_NUMBER   39
#define UART4_IRQ_NUMBER    52
#define UART5_IRQ_NUMBER    53


/*******************************************************/

#define FLASH_BASEADDR   0x08000000U     /*Base address of Flash memeory 1MB 256 pages of 2KB*/
#define SRAM1_BASEADDR   0x20000000U     /*Base address of SRAM1 memory 96KB*/
#define SRAM2_BASEADDR   0x10000000U     /*Base address of SRAM2 memory 32KB*/
#define SRAM             SRAM1_BASEADDR

#define APB1_PERIPHERAL_BASE  0x40000000U
#define APB2_PERIPHERAL_BASE  0x40010000U

#define AHB1_PERIPHERAL_BASE  0x40020000U
#define AHB2_PERIPHERAL_BASE  0x48000000U

#define RCC_BASEADDR 0x40021000U

#define EXTI_BASEADDR 0x40010400U

#define SYSCFG_BASEADDR 0x40010000U

/*GPIO Base Addresses and each size is 1KB*/
#define GPIOA_BASEADDR 0x48000000U
#define GPIOB_BASEADDR 0x48000400U
#define GPIOC_BASEADDR 0x48000800U
#define GPIOD_BASEADDR 0x48000C00U
#define GPIOE_BASEADDR 0x48001000U
#define GPIOF_BASEADDR 0x48001400U
#define GPIOG_BASEADDR 0x48001800U
#define GPIOH_BASEADDR 0x48001C00U


/*Timers Base addresses and Each size is 1KB*/
#define TIM2_BASADDR 0x40000000U
#define TIM3_BASADDR 0x40000400U
#define TIM4_BASADDR 0x40000800U
#define TIM5_BASADDR 0x40000C00U
#define TIM6_BASADDR 0x40001000U
#define TIM7_BASADDR 0x40001400U

/*SPI Base Addresses and Each size is 1KB*/
#define SPI1_BASEADDR 0x40013000U
#define SPI2_BASEADDR 0x40003800U
#define SPI3_BASEADDR 0x40003C00U

/*I2C Base Addresses Each size is 1KB*/
#define I2C1_BASEADDR 0x40005400U
#define I2C2_BASEADDR 0x40005800U
#define I2C3_BASEADDR 0x40005C00U

/*USART Base Address Each size 1KB*/
#define USART1_BASEADDR 0x40013800U
#define USART2_BASEADDR 0x40004400U
#define USART3_BASEADDR 0x40004800U

#define UART4_BASEADDR 0x40004C00U
#define UART5_BASEADDR 0x40005000U

#define ENABLE   1
#define DISABLE  0
#define SET      ENABLE
#define RESET    DISABLE
#define FLAG_SET   1
#define FLAG_RESET 0

typedef struct
{
	volatile uint32_t MODER;
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFRL;
	volatile uint32_t AFRH;
	volatile uint32_t BRR;
	volatile uint32_t ASCR;
}GPIO_RegDef_t;

typedef struct
{
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t CR3;
	volatile uint32_t BRR;
	volatile uint32_t GTPR;
	volatile uint32_t RTOR;
	volatile uint32_t RQR;
	volatile uint32_t ISR;
	volatile uint32_t ICR;
	volatile uint32_t RDR;
	volatile uint32_t TDR;
}USART_RegDef_t;

#define GPIOA ((GPIO_RegDef_t *)GPIOA_BASEADDR)
#define GPIOB ((GPIO_RegDef_t *)GPIOB_BASEADDR)
#define GPIOC ((GPIO_RegDef_t *)GPIOC_BASEADDR)
#define GPIOD ((GPIO_RegDef_t *)GPIOD_BASEADDR)
#define GPIOE ((GPIO_RegDef_t *)GPIOE_BASEADDR)
#define GPIOF ((GPIO_RegDef_t *)GPIOF_BASEADDR)
#define GPIOG ((GPIO_RegDef_t *)GPIOG_BASEADDR)
#define GPIOH ((GPIO_RegDef_t *)GPIOH_BASEADDR)

#define SPI1 ((SPI_RegDef_t *)SPI1_BASEADDR)
#define SPI2 ((SPI_RegDef_t *)SPI2_BASEADDR)
#define SPI3 ((SPI_RegDef_t *)SPI3_BASEADDR)

#define I2C1 ((I2C_RegDef_t *)I2C1_BASEADDR)
#define I2C2 ((I2C_RegDef_t *)I2C2_BASEADDR)
#define I2C3 ((I2C_RegDef_t *)I2C3_BASEADDR)

#define USART1 ((USART_RegDef_t *)USART1_BASEADDR)
#define USART2 ((USART_RegDef_t *)USART2_BASEADDR)
#define USART3 ((USART_RegDef_t *)USART3_BASEADDR)

#define UART4 ((USART_RegDef_t *)UART4_BASEADDR)
#define UART5 ((USART_RegDef_t *)UART5_BASEADDR)

typedef struct
{
    volatile uint32_t CR;             // 0x00
    volatile uint32_t ICSCR;          // 0x04
    volatile uint32_t CFGR;           // 0x08
    volatile uint32_t PLLCFGR;        // 0x0C
    volatile uint32_t PLLSAI1CFGR;    // 0x10
    volatile uint32_t PLLSAI2CFGR;    // 0x14
    volatile uint32_t CIER;           // 0x18
    volatile uint32_t CIFR;           // 0x1C
    volatile uint32_t CICR;           // 0x20
    volatile uint32_t RESERVED0;      // 0x24

    volatile uint32_t AHB1RSTR;       // 0x28
    volatile uint32_t AHB2RSTR;       // 0x2C
    volatile uint32_t AHB3RSTR;       // 0x30
    volatile uint32_t RESERVED1;      // 0x34

    volatile uint32_t APB1RSTR1;      // 0x38
    volatile uint32_t APB1RSTR2;      // 0x3C
    volatile uint32_t APB2RSTR;       // 0x40
    volatile uint32_t RESERVED2;      // 0x44

    volatile uint32_t AHB1ENR;        // 0x48
    volatile uint32_t AHB2ENR;        // 0x4C
    volatile uint32_t AHB3ENR;        // 0x50
    volatile uint32_t RESERVED3;      // 0x54

    volatile uint32_t APB1ENR1;       // 0x58
    volatile uint32_t APB1ENR2;       // 0x5C
    volatile uint32_t APB2ENR;        // 0x60
    volatile uint32_t RESERVED4;      // 0x64

    volatile uint32_t AHB1SMENR;      // 0x68
    volatile uint32_t AHB2SMENR;      // 0x6C
    volatile uint32_t AHB3SMENR;      // 0x70
    volatile uint32_t RESERVED5;      // 0x74

    volatile uint32_t APB1SMENR1;     // 0x78
    volatile uint32_t APB1SMENR2;     // 0x7C
    volatile uint32_t APB2SMENR;      // 0x80
    volatile uint32_t RESERVED6;      // 0x84

    volatile uint32_t CCIPR;          // 0x88
    volatile uint32_t RESERVED7;      // 0x8C

    volatile uint32_t BDCR;           // 0x90
    volatile uint32_t CSR;            // 0x94
    volatile uint32_t CRRCR;          // 0x98
    volatile uint32_t CCIPR2;         // 0x9C

} RCC_RegDef_t;

typedef struct
{
    volatile uint32_t MEMRMP;
    volatile uint32_t CFGR1;
    volatile uint32_t EXTICR[4];
    volatile uint32_t SCSR;
    volatile uint32_t CFGR2;
    volatile uint32_t SWPR;
    volatile uint32_t SKR;
    volatile uint32_t SWPR2;
}SYSCFG_RegDef_t;

//EXTI Peripheral register structure
typedef struct
{
	volatile uint32_t IMR1;
	volatile uint32_t EMR1;
	volatile uint32_t RTSR1;
	volatile uint32_t FTSR1;
	volatile uint32_t SWIER1;
	volatile uint32_t PR1;
	volatile uint32_t RESERVED1;
	volatile uint32_t RESERVED2;
	volatile uint32_t IMR2;
	volatile uint32_t EMR2;
	volatile uint32_t RTSR2;
	volatile uint32_t FTSR2;
	volatile uint32_t SWIER2;
	volatile uint32_t PR2;
}EXTI_RegDef_t;

#define RCC ((RCC_RegDef_t *)RCC_BASEADDR)
#define EXTI ((EXTI_RegDef_t *)EXTI_BASEADDR)
#define SYSCFG ((SYSCFG_RegDef_t *)SYSCFG_BASEADDR)

#define GPIOA_PCLK_EN() (RCC->AHB2ENR |= (1 << 0))
#define GPIOB_PCLK_EN() (RCC->AHB2ENR |= (1 << 1))
#define GPIOC_PCLK_EN() (RCC->AHB2ENR |= (1 << 2))
#define GPIOD_PCLK_EN() (RCC->AHB2ENR |= (1 << 3))
#define GPIOE_PCLK_EN() (RCC->AHB2ENR |= (1 << 4))
#define GPIOF_PCLK_EN() (RCC->AHB2ENR |= (1 << 5))
#define GPIOG_PCLK_EN() (RCC->AHB2ENR |= (1 << 6))
#define GPIOH_PCLK_EN() (RCC->AHB2ENR |= (1 << 7))

#define SYSCFG_PCLK_EN() (RCC->APB2ENR |= (1 << 0))

#define SPI1_PCLK_EN() (RCC->APB2ENR |= (1 << 12))
#define SPI2_PCLK_EN() (RCC->APB1ENR1 |= (1 << 14))
#define SPI3_PCLK_EN() (RCC->APB1ENR1 |= (1 << 15))

#define SPI1_PCLK_DI() (RCC->APB2ENR &= ~(1 << 12))
#define SPI2_PCLK_DI() (RCC->APB1ENR1 &= ~(1 << 14))
#define SPI3_PCLK_DI() (RCC->APB1ENR1 &= ~(1 << 15))

#define SPI1_REG_RESET() do{ (RCC->APB2RSTR |= (1 << 12)); (RCC->APB2RSTR &= ~(1 << 12)); }while(0)
#define SPI2_REG_RESET() do{ (RCC->APB1RSTR1 |= (1 << 14)); (RCC->APB1RSTR1 &= ~(1 << 14)); }while(0)
#define SPI3_REG_RESET() do{ (RCC->APB1RSTR1 |= (1 << 15)); (RCC->APB1RSTR1 &= ~(1 << 15)); }while(0)

#define I2C1_PCLK_EN() (RCC->APB1ENR1 |= (1 << 21))
#define I2C2_PCLK_EN() (RCC->APB1ENR1 |= (1 << 22))
#define I2C3_PCLK_EN() (RCC->APB1ENR1 |= (1 << 23))

#define I2C1_PCLK_DI() (RCC->APB1ENR1 &= ~(1 << 21))
#define I2C2_PCLK_DI() (RCC->APB1ENR1 &= ~(1 << 22))
#define I2C3_PCLK_DI() (RCC->APB1ENR1 &= ~(1 << 23))

#define I2C1_REG_RESET() do{ (RCC->APB1RSTR1 |= (1 << 21)); (RCC->APB1RSTR1 &= ~(1 << 21)); }while(0)
#define I2C2_REG_RESET() do{ (RCC->APB1RSTR1 |= (1 << 22)); (RCC->APB1RSTR1 &= ~(1 << 22)); }while(0)
#define I2C3_REG_RESET() do{ (RCC->APB1RSTR1 |= (1 << 23)); (RCC->APB1RSTR1 &= ~(1 << 23)); }while(0)


#define USART1_PCLK_EN() (RCC->APB2ENR |= (1 << 14))
#define USART2_PCLK_EN() (RCC->APB1ENR1 |= (1 << 17))
#define USART3_PCLK_EN() (RCC->APB1ENR1 |= (1 << 18))

#define UART4_PCLK_EN() (RCC->APB1ENR1 |= (1 << 19))
#define UART5_PCLK_EN() (RCC->APB1ENR1 |= (1 << 20))

#define USART1_PCLK_DI() (RCC->APB2ENR &= ~(1 << 14))
#define USART2_PCLK_DI() (RCC->APB1ENR1 &= ~(1 << 17))
#define USART3_PCLK_DI() (RCC->APB1ENR1 &= ~(1 << 18))

#define UART4_PCLK_DI() (RCC->APB1ENR1 &= ~(1 << 19))
#define UART5_PCLK_DI() (RCC->APB1ENR1 &= ~(1 << 20))

#define USART1_REG_RESET() do{ (RCC->APB2RSTR |= (1 << 14)); (RCC->APB2RSTR &= ~(1 << 14)); }while(0)
#define USART2_REG_RESET() do{ (RCC->APB1RSTR1 |= (1 << 17)); (RCC->APB1RSTR1 &= ~(1 << 17)); }while(0)
#define USART3_REG_RESET() do{ (RCC->APB1RSTR1 |= (1 << 18)); (RCC->APB1RSTR1 &= ~(1 << 18)); }while(0)
#define UART4_REG_RESET() do{ (RCC->APB1RSTR1 |= (1 << 19)); (RCC->APB1RSTR1 &= ~(1 << 19)); }while(0)
#define UART5_REG_RESET() do{ (RCC->APB1RSTR1 |= (1 << 20)); (RCC->APB1RSTR1 &= ~(1 << 20)); }while(0)


#define GPIO_BASE_ADDR_TO_CODE(x) \
    (((x)==GPIOA)?0: \
     ((x)==GPIOB)?1: \
     ((x)==GPIOC)?2: \
     ((x)==GPIOD)?3: \
     ((x)==GPIOE)?4: \
     ((x)==GPIOF)?5: \
     ((x)==GPIOG)?6: \
     ((x)==GPIOH)?7:0)


#define GPIOA_PCLK_DI() (RCC->AHB2ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI() (RCC->AHB2ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI() (RCC->AHB2ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI() (RCC->AHB2ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI() (RCC->AHB2ENR &= ~(1 << 4))
#define GPIOF_PCLK_DI() (RCC->AHB2ENR &= ~(1 << 5))
#define GPIOG_PCLK_DI() (RCC->AHB2ENR &= ~(1 << 6))
#define GPIOH_PCLK_DI() (RCC->AHB2ENR &= ~(1 << 7))

#define GPIOA_REG_RESET() do{ (RCC->AHB2RSTR |= (1 << 0)); (RCC->AHB2RSTR &= ~(1 << 0)); }while(0)
#define GPIOB_REG_RESET() do{ (RCC->AHB2RSTR |= (1 << 1)); (RCC->AHB2RSTR &= ~(1 << 1)); }while(0)
#define GPIOC_REG_RESET() do{ (RCC->AHB2RSTR |= (1 << 2)); (RCC->AHB2RSTR &= ~(1 << 2)); }while(0)
#define GPIOD_REG_RESET() do{ (RCC->AHB2RSTR |= (1 << 3)); (RCC->AHB2RSTR &= ~(1 << 3)); }while(0)
#define GPIOE_REG_RESET() do{ (RCC->AHB2RSTR |= (1 << 4)); (RCC->AHB2RSTR &= ~(1 << 4)); }while(0)
#define GPIOF_REG_RESET() do{ (RCC->AHB2RSTR |= (1 << 5)); (RCC->AHB2RSTR &= ~(1 << 5)); }while(0)
#define GPIOG_REG_RESET() do{ (RCC->AHB2RSTR |= (1 << 6)); (RCC->AHB2RSTR &= ~(1 << 6)); }while(0)
#define GPIOH_REG_RESET() do{ (RCC->AHB2RSTR |= (1 << 7)); (RCC->AHB2RSTR &= ~(1 << 7)); }while(0)

#endif /* STM32L476XX_H_ */
