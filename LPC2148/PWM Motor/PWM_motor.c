#include <LPC213x.h>

/* Function Prototypes */
void UART0_Init(void);
void UART0_TxChar(char ch);
void UART0_TxString(char *str);

void PWM_Init(void);
void SetSpeed(unsigned int duty);

void delay_ms(unsigned int ms);

/*--------------------------------------------------*/
/* Delay Function */
/*--------------------------------------------------*/
void delay_ms(unsigned int ms)
{
    unsigned int i, j;

    for(i=0; i<ms; i++)
    {
        for(j=0; j<6000; j++);
    }
}

/*--------------------------------------------------*/
/* UART Functions */
/*--------------------------------------------------*/
void UART0_Init(void)
{
    /* P0.0 = TXD0, P0.1 = RXD0 */
    PINSEL0 |= 0x00000005;

    U0LCR = 0x83;      /* 8-bit, 1 stop bit, DLAB=1 */

    U0DLL = 97;        /* 9600 baud @ 15MHz PCLK */
    U0DLM = 0;

    U0LCR = 0x03;      /* DLAB=0 */
}

void UART0_TxChar(char ch)
{
    while(!(U0LSR & 0x20));

    U0THR = ch;
}

void UART0_TxString(char *str)
{
    while(*str)
    {
        UART0_TxChar(*str++);
    }
}

/*--------------------------------------------------*/
/* PWM Functions */
/*--------------------------------------------------*/
void PWM_Init(void)
{
    /* Configure P0.7 as PWM2 */
    PINSEL0 &= ~(3<<14);
    PINSEL0 |=  (2<<14);

    /* No prescaler */
    PWMPR = 0;

    /*
       PCLK = 15MHz

       PWM Frequency
       = 15000000 / 15000
       = 1000Hz (1kHz)
    */
    PWMMR0 = 15000;

    /* Initial Duty Cycle = 0% */
    PWMMR2 = 0;

    /* Reset counter when MR0 matches */
    PWMMCR = (1<<1);

    /* Enable PWM2 Output */
    PWMPCR = (1<<10);

    /* Load MR0 and MR2 values */
    PWMLER = (1<<0) | (1<<2);

    /* Reset PWM Counter */
    PWMTCR = (1<<1);

    /* Enable Counter + PWM Mode */
    PWMTCR = (1<<0) | (1<<3);
}

void SetSpeed(unsigned int duty)
{
    if(duty >= 100)
    {
        PWMMR2 = PWMMR0 - 1;
    }
    else
    {
        PWMMR2 = (PWMMR0 * duty)/100;
    }

    /* Update PWM Duty Cycle */
    PWMLER = (1<<2);
}

/*--------------------------------------------------*/
/* Main Program */
/*--------------------------------------------------*/
int main(void)
{
    /* Motor Direction Pins */
    IODIR0 |= (1<<8) | (1<<9);

    /* Forward Direction */
    IOSET0 = (1<<8);      /* IN1 = HIGH */
    IOCLR0 = (1<<9);      /* IN2 = LOW */

    UART0_Init();

    PWM_Init();

    while(1)
    {
        SetSpeed(25);
        UART0_TxString("Motor Speed = 25%\r\n");
        delay_ms(3000);

        SetSpeed(50);
        UART0_TxString("Motor Speed = 50%\r\n");
        delay_ms(3000);

        SetSpeed(75);
        UART0_TxString("Motor Speed = 75%\r\n");
        delay_ms(3000);

        SetSpeed(100);
        UART0_TxString("Motor Speed = 100%\r\n");
        delay_ms(3000);
    }
}