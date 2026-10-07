/*
 * stm32l476xx.h
 *
 *  Created on: 10-Aug-2026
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
    __IO uint32_t ASCR;

} GPIO_TypeDef;


/*
 * ============================================================
 * RCC register structure
 * ============================================================
 */

typedef struct {
	__IO uint32_t CR;
	__IO uint32_t ICSCR;
	__IO uint32_t CFGR;
	__IO uint32_t PLL_CFGR;
	__IO uint32_t PLLSAI1_CFGR;
	__IO uint32_t PLLSAI2_CFGR;
	__IO uint32_t CIER;
	__IO uint32_t CIFR;
	__IO uint32_t CICR;
	__IO uint32_t RESERVED1;
	__IO uint32_t AHB1RSTR;
	__IO uint32_t AHB2RSTR;
	__IO uint32_t AHB3RSTR;
	__IO uint32_t RESERVED2;
	__IO uint32_t APB1RSTR1;
	__IO uint32_t APB1RSTR2;
	__IO uint32_t APB2RSTR;
	__IO uint32_t RESERVED3;
	__IO uint32_t AHB1ENR;
	__IO uint32_t AHB2ENR;
	__IO uint32_t AHB3ENR;
	__IO uint32_t RESERVED4;
	__IO uint32_t APB1ENR1;
	__IO uint32_t APB1ENR2;
	__IO uint32_t APB2ENR;
	__IO uint32_t RESERVED5;
	__IO uint32_t AHB1SMENR;
	__IO uint32_t AHB2SMENR;
	__IO uint32_t AHB3SMENR;
	__IO uint32_t RESERVED6;
	__IO uint32_t APB1SMENR1;
	__IO uint32_t APB1SMENR2;
	__IO uint32_t APB2SMENR;
	__IO uint32_t RESERVED7;
	__IO uint32_t CCIPR;
	__IO uint32_t BDCR;
	__IO uint32_t CSR;
	__IO uint32_t CRRCR;
	__IO uint32_t CCIPR2;
}RCC_TypeDef;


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

/******************************************************************************
 * ADC
 ******************************************************************************/

#define ADC1_BASE      0x50040000UL

typedef struct
{
    __IO uint32_t ISR;          /* 0x00 */
    __IO uint32_t IER;          /* 0x04 */
    __IO uint32_t CR;           /* 0x08 */
    __IO uint32_t CFGR;         /* 0x0C */
    __IO uint32_t CFGR2;        /* 0x10 */
    __IO uint32_t SMPR1;        /* 0x14 */
    __IO uint32_t SMPR2;        /* 0x18 */
    uint32_t RESERVED0;      /* 0x1C-0x20 */
    __IO uint32_t TR1;          /* 0x20 */
    __IO uint32_t TR2;          /* 0x24 */
    __IO uint32_t TR3;          /* 0x28 */
    uint32_t RESERVED1;         /* 0x2C */
    __IO uint32_t SQR1;         /* 0x30 */
    __IO uint32_t SQR2;         /* 0x34 */
    __IO uint32_t SQR3;         /* 0x38 */
    __IO uint32_t SQR4;         /* 0x3C */
    __IO uint32_t DR;           /* 0x40 */
    uint32_t RESERVED2[2];
    __IO uint32_t JSQR;
    uint32_t RESERVED3[4];
    __IO uint32_t OFR1;
    __IO uint32_t OFR2;
    __IO uint32_t OFR3;
    __IO uint32_t OFR4;
    uint32_t RESERVED4[4];
    __IO uint32_t JDR1;
    __IO uint32_t JDR2;
    __IO uint32_t JDR3;
    __IO uint32_t JDR4;
    uint32_t RESERVED5[4];
    __IO uint32_t AWD2CR;
    __IO uint32_t AWD3CR;
    uint32_t RESERVED6[2];
    __IO uint32_t DIFSEL;
    __IO uint32_t CALFACT;

} ADC_TypeDef;

#define ADC1    ((ADC_TypeDef *)ADC1_BASE)

/******************************************************************************
 * ADC CR bits
 ******************************************************************************/

#define ADC_CR_ADEN            (1U << 0)
#define ADC_CR_ADDIS           (1U << 1)
#define ADC_CR_ADSTART         (1U << 2)
#define ADC_CR_ADSTP           (1U << 4)
#define ADC_CR_ADVREGEN        (1U << 28)
#define ADC_CR_DEEPPWD         (1U << 29)
#define ADC_CR_ADCAL           (1U << 31)

/******************************************************************************
 * ADC ISR bits
 ******************************************************************************/

#define ADC_ISR_ADRDY          (1U << 0)
#define ADC_ISR_EOSMP          (1U << 1)
#define ADC_ISR_EOC            (1U << 2)
#define ADC_ISR_EOS            (1U << 3)
#define ADC_ISR_OVR            (1U << 4)


#endif /* STM32L476XX_H_ */
