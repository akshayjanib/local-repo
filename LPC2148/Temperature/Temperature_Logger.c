#include <LPC21xx.h>

/* Function Prototypes */
void ADC0_Init(void);
unsigned int ADC0_Read(void);

void UART0_Init(void);
void UART0_TxChar(char ch);
void UART0_TxString(char *str);

void delay_ms(unsigned int ms);
void int_to_str(int num,char *str);

/* Delay Function */
void delay_ms(unsigned int ms)
{
    unsigned int i,j;

    for(i=0;i<ms;i++)
        for(j=0;j<6000;j++);
}

/* ADC Initialization */
void ADC0_Init(void)
{
    PINSEL1 &= ~(3<<24);
    PINSEL1 |=  (1<<24);      // P0.28 = AD0.1

    ADCR = 0x00200402;
}

/* ADC Read Function */
unsigned int ADC0_Read(void)
{
    unsigned int adc_value;

    ADCR |= (1<<24);          // Start Conversion

    while(!(ADDR & 0x80000000));

    adc_value = (ADDR >> 6) & 0x3FF;

    ADCR &= ~(1<<24);

    return adc_value;
}

/* UART Initialization */
void UART0_Init(void)
{
    PINSEL0 |= 0x00000005;    // TXD0 RXD0

    U0LCR = 0x83;

    U0DLL = 97;               // 9600 baud @15MHz
    U0DLM = 0;

    U0LCR = 0x03;
}

/* UART Send Character */
void UART0_TxChar(char ch)
{
    while(!(U0LSR & (1<<5)));

    U0THR = ch;
}

/* UART Send String */
void UART0_TxString(char *str)
{
    while(*str)
    {
        UART0_TxChar(*str++);
    }
}

/* Integer to String */
void int_to_str(int num,char *str)
{
    int i=0,j;
    char temp[10];

    if(num==0)
    {
        str[0]='0';
        str[1]='\0';
        return;
    }

    while(num)
    {
        temp[i++]=(num%10)+'0';
        num/=10;
    }

    for(j=0;j<i;j++)
        str[j]=temp[i-j-1];

    str[i]='\0';
}

/* Main Program */
int main(void)
{
    unsigned int adc;
    float voltage,temp;
    int temperature;
    char buf[20];

    UART0_Init();

    ADC0_Init();

    while(1)
    {
        adc = ADC0_Read();

        voltage = (adc * 3.3) / 1023.0;

        /* LM35 Calculation */
        temp = (voltage - 0.5) * 100.0;

        temperature = (int)temp;

        UART0_TxString("Temperature = ");

        int_to_str(temperature,buf);
        UART0_TxString(buf);

        UART0_TxString(" C\r\n");

        delay_ms(1000);
    }
}