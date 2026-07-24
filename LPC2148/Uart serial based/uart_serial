#include <LPC214x.h>
#include <string.h>

char rx_buffer[20];
unsigned int index = 0;

void delay_ms(unsigned int ms)
{
    unsigned int i,j;

    for(i=0;i<ms;i++)
    {
        for(j=0;j<6000;j++);
    }
}

void UART0_Init(void)
{
    PINSEL0 |= 0x00000005;      // P0.0=TXD0, P0.1=RXD0

    U0LCR = 0x83;               // 8-bit,1 stop,no parity,DLAB=1

    U0DLL = 97;                 // 9600 baud @15MHz
    U0DLM = 0;

    U0LCR = 0x03;               // DLAB=0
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

char UART0_RxChar(void)
{
    while(!(U0LSR & 0x01));

    return U0RBR;
}

void Process_Command(char *cmd)
{
    if(strcmp(cmd,"LEDON")==0)
    {
        IOSET0 = (1<<16);

        UART0_TxString("LED ON\r\n");
    }

    else if(strcmp(cmd,"LEDOFF")==0)
    {
        IOCLR0 = (1<<16);

        UART0_TxString("LED OFF\r\n");
    }

    else if(strcmp(cmd,"STATUS")==0)
    {
        if(IOPIN0 & (1<<16))
            UART0_TxString("LED STATUS: ON\r\n");
        else
            UART0_TxString("LED STATUS: OFF\r\n");
    }

    else
    {
        UART0_TxString("INVALID COMMAND\r\n");
    }
}

int main()
{
    char ch;

    UART0_Init();

    IODIR0 |= (1<<16);

    UART0_TxString("\r\nUART TERMINAL READY\r\n");

    while(1)
    {
        UART0_TxString("Sensor Value = 100\r\n");

        delay_ms(1000);

        if(U0LSR & 0x01)
        {
            ch = U0RBR;

            if(ch=='\r')
            {
                rx_buffer[index]='\0';

                Process_Command(rx_buffer);

                index=0;
            }
            else
            {
                rx_buffer[index++] = ch;
            }
        }
    }
}