#include <LPC21xx.h>

/* Global Variables */

char arr[13];
unsigned char flag;

unsigned char sec,min,hour;
unsigned int addr = 0x0000;

/* EEPROM Commands */

#define WREN   0x06
#define WRITE  0x02
#define READ   0x03
#define RDSR   0x05

#define CS_LOW()   IOCLR0 = (1<<7)
#define CS_HIGH()  IOSET0 = (1<<7)

/* Function Prototypes */

void delay_ms(unsigned int ms);

void SPI0_Init(void);
unsigned char SPI0_TxRx(unsigned char data);
void EEPROM_WriteEnable(void);
void EEPROM_WriteByte(unsigned int addr,unsigned char data);
unsigned char EEPROM_ReadByte(unsigned int addr);

void uart0_init(void);
void uart0_tx_char(char ch);
void uart0_tx_string(char *ptr);
void uart0_tx_integer(unsigned int num);

void config_vic_for_uart0(void);
void en_uart0_interrupt(void);

void convert_time(char *time);
void store_flash(void);
void read_flash(void);

/* Delay */

void delay_ms(unsigned int ms)
{
    T0PC = 0;
    T0PR = 15000-1;

    T0TCR = 0x01;

    while(T0TC < ms);

    T0TCR = 0x03;
    T0TCR = 0x00;
}

/* UART ISR */

void UART0_Handler(void)__irq
{
    static unsigned char i = 0;
    int r;

    r = U0IIR;
    r = (r >> 1) & 0x07;

    if(r == 2)
    {
        arr[i] = U0RBR;
        i++;

        if(arr[i-1] == '\r')
        {
            flag = 1;
            arr[i-1] = '\0';
            i = 0;
        }

        if(i == 6)
        {
            flag = 1;
            arr[i] = '\0';
            i = 0;
        }
    }

    VICVectAddr = 0;
}

/* UART Functions */

void uart0_init(void)
{
    PINSEL0 |= 0x00000005;

    U0LCR = 0x83;

    U0DLL = 97;
    U0DLM = 0;

    U0LCR = 0x03;
}

void uart0_tx_char(char ch)
{
    while(!(U0LSR & 0x20));

    U0THR = ch;
}

void uart0_tx_string(char *ptr)
{
    while(*ptr)
    {
        uart0_tx_char(*ptr++);
    }
}

void uart0_tx_integer(unsigned int num)
{
    char buf[10];
    int i = 0;

    if(num == 0)
    {
        uart0_tx_char('0');
        return;
    }

    while(num)
    {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }

    while(i)
    {
        uart0_tx_char(buf[--i]);
    }
}

void config_vic_for_uart0(void)
{
    VICIntSelect = 0;

    VICVectCntl0 = 6 | (1<<5);

    VICVectAddr0 = (unsigned int)UART0_Handler;

    VICIntEnable |= (1<<6);
}

void en_uart0_interrupt(void)
{
    U0IER = 1;
}

/* SPI Functions */

void SPI0_Init(void)
{
    PINSEL0 |= 0x00001500;

    IODIR0 |= (1<<7);

    CS_HIGH();

    S0SPCR = (1<<5) | (1<<3);

    S0SPCCR = 8;
}

unsigned char SPI0_TxRx(unsigned char data)
{
    S0SPDR = data;

    while(!(S0SPSR & (1<<7)));

    return S0SPDR;
}

void EEPROM_WriteEnable(void)
{
    CS_LOW();

    SPI0_TxRx(WREN);

    CS_HIGH();
}

void EEPROM_WriteByte(unsigned int addr,unsigned char data)
{
    EEPROM_WriteEnable();

    CS_LOW();

    SPI0_TxRx(WRITE);

    SPI0_TxRx((addr>>8)&0xFF);
    SPI0_TxRx(addr&0xFF);

    SPI0_TxRx(data);

    CS_HIGH();

    delay_ms(10);
}

unsigned char EEPROM_ReadByte(unsigned int addr)
{
    unsigned char data;

    CS_LOW();

    SPI0_TxRx(READ);

    SPI0_TxRx((addr>>8)&0xFF);
    SPI0_TxRx(addr&0xFF);

    data = SPI0_TxRx(0xFF);

    CS_HIGH();

    return data;
}

/* Time Conversion */

void convert_time(char *time)
{
    hour = ((time[0]-'0')*10)+(time[1]-'0');

    min = ((time[2]-'0')*10)+(time[3]-'0');

    sec = ((time[4]-'0')*10)+(time[5]-'0');
}

/* EEPROM Store */

void store_flash(void)
{
    if((addr+3) < 0x7FFF)
    {
        EEPROM_WriteByte(addr,hour);
        addr++;

        EEPROM_WriteByte(addr,min);
        addr++;

        EEPROM_WriteByte(addr,sec);
        addr++;
    }
    else
    {
        uart0_tx_string("Flash is Full\r\n");
    }
}

/* EEPROM Read */

void read_flash(void)
{
    unsigned char read;

    uart0_tx_string("Stored Value : ");

    read = EEPROM_ReadByte(addr-3);
    uart0_tx_integer(read);

    uart0_tx_char(':');

    read = EEPROM_ReadByte(addr-2);
    uart0_tx_integer(read);

    uart0_tx_char(':');

    read = EEPROM_ReadByte(addr-1);
    uart0_tx_integer(read);

    uart0_tx_string("\r\n");
}

/* Main */

int main(void)
{
    SPI0_Init();

    uart0_init();

    config_vic_for_uart0();

    en_uart0_interrupt();

    uart0_tx_string("Waiting for data receive\r\n");

    while(1)
    {
        if(flag == 1)
        {
            flag = 0;

            uart0_tx_string("Data Received : ");
            uart0_tx_string(arr);
            uart0_tx_string("\r\n");

            convert_time(arr);

            store_flash();

            read_flash();
        }

        delay_ms(2000);
    }
}