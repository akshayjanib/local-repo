#include "stm32l476xx.h"
#include <stdint.h>

#define SYSCLK_FREQ     16000000U
#define UART_BAUDRATE   115200U

#define USART1_TX_DMA   DMA1_Channel4
#define USART1_RX_DMA   DMA1_Channel5

volatile uint8_t tx_done = 0;
volatile uint8_t rx_done = 0;

volatile uint8_t rx_data;

void Clock_Init(void);
void GPIO_Init(void);
void USART1_Init(void);
void DMA_Init(void);

void UART1_DMA_TX(uint8_t *data, uint16_t length);
void UART1_DMA_RX(uint8_t *data, uint16_t length);

void DMA1_Channel4_IRQHandler(void);
void DMA1_Channel5_IRQHandler(void);

int main(void)
{
    uint8_t message[] = "USART1 DMA TEST\r\n";

    Clock_Init();
    GPIO_Init();
    USART1_Init();
    DMA_Init();

	UART1_DMA_TX(message, sizeof(message)-1);

	while(USART1_TX_DMA->CNDTR != 0);

    UART1_DMA_RX((uint8_t *)&rx_data, 1);

    while (1)
    {
        if (rx_done)
        {
        	UART1_DMA_TX(message, sizeof(message)-1);

        	while(USART1_TX_DMA->CNDTR != 0);

            UART1_DMA_RX((uint8_t *)&rx_data, 1);
        }
    }
}

void Clock_Init(void)
{
    /*
     * Enable HSI16
     */
    RCC->CR |= (1U << 8);

    /*
     * Wait for HSI16 ready
     */
    while (!(RCC->CR & (1U << 10)));

    /*
     * Select HSI16 as SYSCLK
     *
     * RCC_CFGR SW bits = 01
     */
    RCC->CFGR &= ~(3U << 0);
    RCC->CFGR |= (1U << 0);

    /*
     * Wait until HSI16 becomes SYSCLK
     *
     * SWS bits = 01
     */
    while (((RCC->CFGR >> 2) & 3U) != 1U);
}

void GPIO_Init(void)
{
    /*
     * Enable GPIOA clock
     */
    RCC->AHB2ENR |= (1U << 0);

    /*
     * PA9 -> USART1_TX
     * PA10 -> USART1_RX
     */

    GPIOA->MODER &= ~((3U << 18) | (3U << 20));

    GPIOA->MODER |= ((2U << 18) | (2U << 20));

    /*
     * AF7 -> USART1
     */

    GPIOA->AFR[1] &= ~((0xFU << 4) | (0xFU << 8));

    GPIOA->AFR[1] |= ((7U << 4) | (7U << 8));

    /*
     * No pull-up / pull-down
     */

    GPIOA->PUPDR &= ~((3U << 18) | (3U << 20));

    /*
     * High speed
     */

    GPIOA->OSPEEDR |= ((3U << 18) | (3U << 20));
}

void USART1_Init(void)
{
    /*
     * Enable USART1 clock
     *
     * APB2ENR bit 14
     */

    RCC->APB2ENR |= (1U << 14);

    /*
     * Disable USART1
     */

    USART1->CR1 &= ~(1U << 0);

    /*
     * 16 MHz / 115200
     *
     * BRR = 138
     */

    USART1->BRR = SYSCLK_FREQ / UART_BAUDRATE;

    /*
     * 8-bit
     * No parity
     */

    USART1->CR1 = 0;

    /*
     * TE = bit 3
     */

    USART1->CR1 |= (1U << 3);

    /*
     * RE = bit 2
     */

    USART1->CR1 |= (1U << 2);

    /*
     * Enable DMA transmitter
     *
     * CR3 DMAT = bit 7
     */

    USART1->CR3 |= (1U << 7);

    /*
     * Enable DMA receiver
     *
     * CR3 DMAR = bit 6
     */

    USART1->CR3 |= (1U << 6);

    /*
     * Enable USART
     */

    USART1->CR1 |= (1U << 0);

    /*
     * Wait until USART is ready
     */

    while (!(USART1->ISR & (1U << 21)));
}

void DMA_Init(void)
{
    /*
     * Enable DMA1 clock
     */

    RCC->AHB1ENR |= (1U << 0);

    /*
     * Disable DMA channels
     */

    USART1_TX_DMA->CCR &= ~(1U << 0);
    USART1_RX_DMA->CCR &= ~(1U << 0);

    /*
     * DMA1 request mapping
     *
     * Channel 4 -> USART1_TX -> Request 2
     * Channel 5 -> USART1_RX -> Request 2
     */

    DMA1->CSELR &= ~((0xFU << 12) | (0xFU << 16));

    DMA1->CSELR |= ((2U << 12) | (2U << 16));

    /*
     * Clear Channel 4 configuration
     */

    USART1_TX_DMA->CCR = 0;

    /*
     * Transfer complete interrupt
     */

    USART1_TX_DMA->CCR |= (1U << 1);

    /*
     * Memory increment
     */

    USART1_TX_DMA->CCR |= (1U << 7);

    /*
     * Peripheral increment disabled
     */

    USART1_TX_DMA->CCR &= ~(1U << 6);

    /*
     * Circular mode disabled
     */

    USART1_TX_DMA->CCR &= ~(1U << 5);

    /*
     * Memory -> Peripheral
     */

    USART1_TX_DMA->CCR |= (1U << 4);

    /*
     * 8-bit memory size
     * 8-bit peripheral size
     */

    USART1_TX_DMA->CCR &= ~((3U << 8) | (3U << 10));

    /*
     * Clear Channel 5 configuration
     */

    USART1_RX_DMA->CCR = 0;

    /*
     * Transfer complete interrupt
     */

    USART1_RX_DMA->CCR |= (1U << 1);

    /*
     * Memory increment
     */

    USART1_RX_DMA->CCR |= (1U << 7);

    /*
     * Peripheral increment disabled
     */

    USART1_RX_DMA->CCR &= ~(1U << 6);

    /*
     * Circular mode disabled
     */

    USART1_RX_DMA->CCR &= ~(1U << 5);

    /*
     * Peripheral -> Memory
     */

    USART1_RX_DMA->CCR &= ~(1U << 4);

    /*
     * 8-bit memory size
     * 8-bit peripheral size
     */

    USART1_RX_DMA->CCR &= ~((3U << 8) | (3U << 10));

    /*
     * Enable DMA interrupts in NVIC
     */

    NVIC_EnableIRQ(DMA1_Channel4_IRQn);
    NVIC_EnableIRQ(DMA1_Channel5_IRQn);
}

void UART1_DMA_TX(uint8_t *data, uint16_t length)
{
    tx_done = 0;

    /*
     * Disable DMA channel
     */

    USART1_TX_DMA->CCR &= ~(1U << 0);

    /*
     * Clear all Channel 4 flags
     */

    DMA1->IFCR = (1U << 12) |
                 (1U << 13) |
                 (1U << 14) |
                 (1U << 15);

    /*
     * Memory address
     */

    USART1_TX_DMA->CMAR = (uint32_t)data;

    /*
     * Peripheral address
     */

    USART1_TX_DMA->CPAR = (uint32_t)&USART1->TDR;

    /*
     * Number of transfers
     */

    USART1_TX_DMA->CNDTR = length;

    /*
     * Enable DMA
     */

    USART1_TX_DMA->CCR |= (1U << 0);
}

void UART1_DMA_RX(uint8_t *data, uint16_t length)
{
    rx_done = 0;

    /*
     * Disable DMA channel
     */

    USART1_RX_DMA->CCR &= ~(1U << 0);

    /*
     * Clear all Channel 5 flags
     */

    DMA1->IFCR = (1U << 16) |
                 (1U << 17) |
                 (1U << 18) |
                 (1U << 19);

    /*
     * Peripheral address
     */

    USART1_RX_DMA->CPAR = (uint32_t)&USART1->RDR;

    /*
     * Memory address
     */

    USART1_RX_DMA->CMAR = (uint32_t)data;

    /*
     * Number of transfers
     */

    USART1_RX_DMA->CNDTR = length;

    /*
     * Enable DMA
     */

    USART1_RX_DMA->CCR |= (1U << 0);
}

void DMA1_CH4_IRQHandler(void)
{
    /*
     * Transfer complete Channel 4
     *
     * TCIF4 = bit 13
     */

    if (DMA1->ISR & (1U << 13))
    {
        /*
         * Clear TCIF4
         */

        DMA1->IFCR = (1U << 13);

        /*
         * Disable DMA channel
         */

        USART1_TX_DMA->CCR &= ~(1U << 0);

        /*
         * Notify main
         */

        tx_done = 1;
    }
}

void DMA1_CH5_IRQHandler(void)
{
    /*
     * Transfer complete Channel 5
     *
     * TCIF5 = bit 17
     */

    if (DMA1->ISR & (1U << 17))
    {
        /*
         * Clear TCIF5
         */

        DMA1->IFCR = (1U << 17);

        /*
         * Disable DMA channel
         */

        USART1_RX_DMA->CCR &= ~(1U << 0);

        /*
         * Notify main
         */

        rx_done = 1;
    }
}
