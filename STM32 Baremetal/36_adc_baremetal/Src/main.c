#include "stm32l476xx.h"
#include <stdint.h>

volatile uint16_t adc_value;

/* ADC Common Registers */
#define ADC_COMMON_BASE     0x50040300UL

typedef struct
{
    uint32_t CSR;
    uint32_t CCR;
    uint32_t CDR;
} ADC_Common_TypeDef;

#define ADC_COMMON ((ADC_Common_TypeDef *)ADC_COMMON_BASE)

void GPIO_Init(void);
void ADC1_Init(void);
uint16_t ADC1_Read(void);

int main(void)
{
    GPIO_Init();
    ADC1_Init();

    while(1)
    {
        adc_value = ADC1_Read();
    }
}

void GPIO_Init(void)
{
    RCC->AHB2ENR |= (1U << 0);

    /* PA1 Analog mode */
    GPIOA->MODER &= ~(3U << 2);
    GPIOA->MODER |=  (3U << 2);

    GPIOA->PUPDR &= ~(3U << 2);

    /* Connect analog switch */
    GPIOA->ASCR |= (1U << 1);
}
void ADC1_Init(void)
{
    /* Enable ADC interface clock */
    RCC->AHB2ENR |= (1U << 13);

    /* Select SYSCLK as ADC clock source */
    RCC->CCIPR &= ~(3U << 28);
    RCC->CCIPR |=  (3U << 28);

    /* ADC common clock mode = synchronous */
    ADC_COMMON->CCR &= ~(3U << 16);

    /* Exit deep power-down */
    ADC1->CR &= ~ADC_CR_DEEPPWD;

    /* Enable ADC voltage regulator */
    ADC1->CR |= ADC_CR_ADVREGEN;

    /* Wait for regulator startup */
    for(volatile uint32_t i = 0; i < 100000; i++);

    /* Ensure ADC disabled before calibration */
    if(ADC1->CR & ADC_CR_ADEN)
    {
        ADC1->CR |= ADC_CR_ADDIS;
        while(ADC1->CR & ADC_CR_ADEN);
    }

    /* Single-ended calibration */
    ADC1->CR &= ~(1U << 30);

    /* Start calibration */
    ADC1->CR |= ADC_CR_ADCAL;

    while(ADC1->CR & ADC_CR_ADCAL);

    /* Clear ADRDY */
    ADC1->ISR |= ADC_ISR_ADRDY;

    /* Enable ADC */
    ADC1->CR |= ADC_CR_ADEN;

    while(!(ADC1->ISR & ADC_ISR_ADRDY));

    /* Sequence length = 1 conversion */
    ADC1->SQR1 &= ~(0xFUL);

    /* Channel 5 (PA0) */
    ADC1->SQR1 &= ~(0x1F << 6);
    ADC1->SQR1 |=  (6U << 6);

    /* Long sample time for channel 5 */
    ADC1->SMPR1 &= ~(7U << 18);
    ADC1->SMPR1 |=  (7U << 18);
}

uint16_t ADC1_Read(void)
{
    /* Start conversion */
    ADC1->CR |= ADC_CR_ADSTART;

    /* Wait EOC */
    while(!(ADC1->ISR & ADC_ISR_EOC));

    return (uint16_t)ADC1->DR;
}
