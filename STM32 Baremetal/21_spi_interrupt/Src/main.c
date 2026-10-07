#include "stm32l476xx.h"
#include "stm32l476xx_gpio_driver.h"
#include "stm32l476xx_spi_driver.h"

SPI_Handle_t SPIHandle;

volatile uint8_t transferDone = 0;

/* JEDEC ID Command */
uint8_t txBuf[4] =
{
    0x9F,
    0xFF,
    0xFF,
    0xFF
};

uint8_t rxBuf[4];

static void delay(void)
{
    for(uint32_t i = 0; i < 500000; i++);
}

int main(void)
{
    GPIO_Handle_t GPIOHandle;

    /********************************************************
     * GPIO Configuration
     *******************************************************/

    GPIO_PClk_Control(GPIOA, ENABLE);

    GPIOHandle.pGPIOx = GPIOA;

    GPIOHandle.GPIO_PinConfig_t.GPIO_PinMode = GPIO_ALTFUN_MODE;
    GPIOHandle.GPIO_PinConfig_t.GPIO_PinAltFunMode = 5;
    GPIOHandle.GPIO_PinConfig_t.GPIO_PinSpeed = GPIO_SPEED_FAST;
    GPIOHandle.GPIO_PinConfig_t.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIOHandle.GPIO_PinConfig_t.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    /* PA5 -> SCK */
    GPIOHandle.GPIO_PinConfig_t.GPIO_PinNumber = GPIO_PIN_NO_5;
    GPIO_Init(&GPIOHandle);

    /* PA6 -> MISO */
    GPIOHandle.GPIO_PinConfig_t.GPIO_PinNumber = GPIO_PIN_NO_6;
    GPIO_Init(&GPIOHandle);

    /* PA7 -> MOSI */
    GPIOHandle.GPIO_PinConfig_t.GPIO_PinNumber = GPIO_PIN_NO_7;
    GPIO_Init(&GPIOHandle);

    /* PA4 -> Chip Select */

    GPIOHandle.GPIO_PinConfig_t.GPIO_PinNumber = GPIO_PIN_NO_4;
    GPIOHandle.GPIO_PinConfig_t.GPIO_PinMode = GPIO_OUTPUT_MODE;
    GPIOHandle.GPIO_PinConfig_t.GPIO_PinAltFunMode = 0;

    GPIO_Init(&GPIOHandle);

    GPIO_Write_OutputPin(GPIOA,
                         GPIO_PIN_NO_4,
                         SET);

    /********************************************************
     * SPI Configuration
     *******************************************************/

    SPIHandle.pSPIx = SPI1;

    SPIHandle.SPI_Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
    SPIHandle.SPI_Config.SPI_BusConfig  = SPI_BUS_CONFIG_FULL_DUPLEX;
    SPIHandle.SPI_Config.SPI_SclkSpeed  = SPI_SCLK_DIV8;
    SPIHandle.SPI_Config.SPI_DFF        = SPI_DFF_8BIT;
    SPIHandle.SPI_Config.SPI_CPOL       = SPI_CPOL_LOW;
    SPIHandle.SPI_Config.SPI_CPHA       = SPI_CPHA_FIRST_EDGE;
    SPIHandle.SPI_Config.SPI_SSM        = SPI_SSM_ENABLE;

    SPI_Init(&SPIHandle);

    /*
     * Enable SPI Peripheral
     */
    SPI_PeripheralControl(SPI1, ENABLE);

    /*
     * Enable SPI Interrupt
     */
    SPI_IRQInterruptConfig(IRQ_NO_SPI1, ENABLE);

    while(1)
    {
        transferDone = 0;

        /*
         * Assert CS
         */
        GPIO_Write_OutputPin(GPIOA,
                             GPIO_PIN_NO_4,
                             RESET);

        /*
         * Start Full Duplex Transfer
         */
        SPI_TransmitReceiveIT(&SPIHandle,
                              txBuf,
                              rxBuf,
                              sizeof(txBuf));

        /*
         * Wait until callback
         */
        while(!transferDone);

        /*
         * Wait until SPI becomes idle
         */
        while(SPI_GetFlagStatus(SPI1,
                                SPI_FLAG_BSY) == FLAG_SET);

        /*
         * Deassert CS
         */
        GPIO_Write_OutputPin(GPIOA,
                             GPIO_PIN_NO_4,
                             SET);

        volatile uint8_t manufacturer = rxBuf[1];
        volatile uint8_t memoryType   = rxBuf[2];
        volatile uint8_t capacity     = rxBuf[3];

        (void)manufacturer;
        (void)memoryType;
        (void)capacity;

        delay();
    }
}

/********************************************************
 * SPI1 IRQ Handler
 *******************************************************/

void SPI1_IRQHandler(void)
{
    SPI_IRQHandling(&SPIHandle);
}

/********************************************************
 * Application Callback
 *******************************************************/

void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,
                                  uint8_t Event)
{
    switch(Event)
    {
        case SPI_EVENT_TXRX_COMPLETE:

            transferDone = 1;
            break;

        case SPI_EVENT_OVERRUN_ERROR:

            SPI_ClearOVRFlag(pSPIHandle->pSPIx);
            break;

        default:
            break;
    }
}
