/*
 * stm32l476xx.h
 *
 *  Created on: 07-Aug-2026
 *      Author: Akshay
 */

#ifndef STM32L476XX_H_
#define STM32L476XX_H_

#include <stdint.h>

#define __IO volatile

/*
 * ============================================================
 * Peripheral base addresses
 * ============================================================
 */

#define PERIPH_BASE             0x40000000UL

#define APB1PERIPH_BASE        PERIPH_BASE
#define APB2PERIPH_BASE        0x40010000UL

#define AHB1PERIPH_BASE        0x40020000UL
#define AHB2PERIPH_BASE        0x48000000UL


/*
 * ============================================================
 * RCC
 * ============================================================
 */

#define RCC_BASE               (AHB1PERIPH_BASE + 0x1000UL)


/*
 * ============================================================
 * GPIO
 * ============================================================
 */

#define GPIOA_BASE             (AHB2PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE             (AHB2PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE             (AHB2PERIPH_BASE + 0x0800UL)


/*
 * ============================================================
 * USART
 * ============================================================
 */

#define USART1_BASE            (APB2PERIPH_BASE + 0x3800UL)
#define USART2_BASE            (APB1PERIPH_BASE + 0x4400UL)


/*
 * ============================================================
 * DMA
 * ============================================================
 */

#define DMA1_BASE              (AHB1PERIPH_BASE + 0x0000UL)


/*
 * ============================================================
 * GPIO register structure
 * ============================================================
 */

typedef struct
{
    __IO uint32_t MODER;
    __IO uint32_t OTYPER;
    __IO uint32_t OSPEEDR;
    __IO uint32_t PUPDR;
    __IO uint32_t IDR;
    __IO uint32_t ODR;
    __IO uint32_t BSRR;
    __IO uint32_t LCKR;
    __IO uint32_t AFR[2];
    __IO uint32_t BRR;

} GPIO_TypeDef;


/*
 * ============================================================
 * RCC register structure
 * ============================================================
 */

typedef struct
{
    __IO uint32_t CR;
    __IO uint32_t ICSCR;
    __IO uint32_t CFGR;
    __IO uint32_t PLLCFGR;
    __IO uint32_t PLLSAI1CFGR;
    __IO uint32_t PLLSAI2CFGR;
    __IO uint32_t CIER;
    __IO uint32_t CIFR;
    __IO uint32_t CICR;
    __IO uint32_t AHB1RSTR;
    __IO uint32_t AHB2RSTR;
    __IO uint32_t AHB3RSTR;
    uint32_t RESERVED0;
    __IO uint32_t APB1RSTR1;
    __IO uint32_t APB1RSTR2;
    __IO uint32_t APB2RSTR;
    uint32_t RESERVED1[2];
    __IO uint32_t AHB1ENR;
    __IO uint32_t AHB2ENR;
    __IO uint32_t AHB3ENR;
    uint32_t RESERVED2;
    __IO uint32_t APB1ENR1;
    __IO uint32_t APB1ENR2;
    __IO uint32_t APB2ENR;
    uint32_t RESERVED3[2];
    __IO uint32_t AHB1SMENR;
    __IO uint32_t AHB2SMENR;
    __IO uint32_t AHB3SMENR;
    uint32_t RESERVED4;
    __IO uint32_t APB1SMENR1;
    __IO uint32_t APB1SMENR2;
    __IO uint32_t APB2SMENR;
    uint32_t RESERVED5[2];
    __IO uint32_t CCIPR;
    __IO uint32_t CSR;
    __IO uint32_t CRRCR;
    __IO uint32_t CCIPR2;

} RCC_TypeDef;


/*
 * ============================================================
 * USART register structure
 * ============================================================
 */

typedef struct
{
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t CR3;
    __IO uint32_t BRR;
    __IO uint32_t GTPR;
    __IO uint32_t RTOR;
    __IO uint32_t RQR;
    __IO uint32_t ISR;
    __IO uint32_t ICR;
    __IO uint32_t RDR;
    __IO uint32_t TDR;
    __IO uint32_t PRESC;

} USART_TypeDef;


/*
 * ============================================================
 * DMA channel
 * ============================================================
 */

typedef struct
{
    __IO uint32_t CCR;
    __IO uint32_t CNDTR;
    __IO uint32_t CPAR;
    __IO uint32_t CMAR;
    __IO uint32_t RESERVED;

} DMA_Channel_TypeDef;


/*
 * ============================================================
 * DMA controller
 * ============================================================
 */

typedef struct
{
    __IO uint32_t ISR;
    __IO uint32_t IFCR;

    DMA_Channel_TypeDef Channel1;
    DMA_Channel_TypeDef Channel2;
    DMA_Channel_TypeDef Channel3;
    DMA_Channel_TypeDef Channel4;
    DMA_Channel_TypeDef Channel5;
    DMA_Channel_TypeDef Channel6;
    DMA_Channel_TypeDef Channel7;

    DMA_Channel_TypeDef RESERVED0;   // add this

    __IO uint32_t CSELR;

} DMA_TypeDef;


/*
 * ============================================================
 * Peripheral pointers
 * ============================================================
 */

#define GPIOA       ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB       ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC       ((GPIO_TypeDef *)GPIOC_BASE)

#define RCC         ((RCC_TypeDef *)RCC_BASE)

#define USART1      ((USART_TypeDef *)USART1_BASE)
#define USART2      ((USART_TypeDef *)USART2_BASE)

#define DMA1        ((DMA_TypeDef *)DMA1_BASE)


/*
 * ============================================================
 * DMA channel pointers
 * ============================================================
 */

#define DMA1_Channel1   (&DMA1->Channel1)
#define DMA1_Channel2   (&DMA1->Channel2)
#define DMA1_Channel3   (&DMA1->Channel3)
#define DMA1_Channel4   (&DMA1->Channel4)
#define DMA1_Channel5   (&DMA1->Channel5)
#define DMA1_Channel6   (&DMA1->Channel6)
#define DMA1_Channel7   (&DMA1->Channel7)


/*
 * ============================================================
 * IRQ numbers
 * ============================================================
 */

typedef enum
{
    DMA1_Channel4_IRQn = 14,
    DMA1_Channel5_IRQn = 15

} IRQn_Type;


/*
 * ============================================================
 * NVIC
 * ============================================================
 */

#define NVIC_ISER0       (*(volatile uint32_t *)0xE000E100UL)

static inline void NVIC_EnableIRQ(IRQn_Type IRQn)
{
    NVIC_ISER0 = (1UL << ((uint32_t)IRQn & 0x1FUL));
}


#endif /* STM32L476XX_H_ */
