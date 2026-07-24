#include <LPC213x.h>

/* Function Prototypes */
void delay_ms(unsigned int ms);

void SPI0_Init(void);
unsigned char SPI0_TxRx(unsigned char data);
void EEPROM_WriteEnable(void);
void EEPROM_WriteByte(unsigned int addr,unsigned char data);
unsigned char EEPROM_ReadByte(unsigned int addr);

void I2C1_SlaveInit(void);

void uart0_init(void);
void uart0_tx_char(char ch);
void uart0_tx_string(char *ptr);
void uart0_tx_integer(unsigned int num);
void uart0_tx_hex(unsigned char data);

unsigned int bcd_to_dec(unsigned char data);
void store_flash(void);
void read_flash(void);

/* Global Variables */

unsigned char sec,min,hour;
unsigned int addr = 0x00;

#define WREN   0x06
#define WRITE  0x02
#define READ   0x03

#define CS_LOW()   IOCLR0 = (1<<7)
#define CS_HIGH()  IOSET0 = (1<<7)

#define SI1 ((I2C1CONSET>>3)&1)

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

void uart0_tx_hex(unsigned char data)
{
    char hex[]="0123456789ABCDEF";

    uart0_tx_char(hex[(data>>4)&0x0F]);
    uart0_tx_char(hex[data&0x0F]);
}

/* SPI EEPROM */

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

/* I2C Slave */

void I2C1_SlaveInit(void)
{
    PINSEL0 &= ~((3<<22)|(3<<28));
    PINSEL0 |=  ((3<<22)|(3<<28));

    I2C1ADR = (0x50<<1);

    I2C1CONSET = (1<<6);
    I2C1CONSET = (1<<2);
}

/* Utility */

unsigned int bcd_to_dec(unsigned char data)
{
    return ((data>>4)*10)+(data&0x0F);
}

void store_flash(void)
{
    if((addr+3)<0x7FFF)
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
        uart0_tx_string("Flash Full\r\n");
    }
}

void read_flash(void)
{
    unsigned char data;

    uart0_tx_string("Stored Value : ");

    data = EEPROM_ReadByte(addr-3);
    uart0_tx_integer(data);

    uart0_tx_char(':');

    data = EEPROM_ReadByte(addr-2);
    uart0_tx_integer(data);

    uart0_tx_char(':');

    data = EEPROM_ReadByte(addr-1);
    uart0_tx_integer(data);

    uart0_tx_string("\r\n");
}

/* Main */

int main(void)
{
    unsigned char last_data = 0xFF;

    SPI0_Init();

    uart0_init();

    I2C1_SlaveInit();

    uart0_tx_string("Waiting for Data...\r\n");

    while(1)
    {
        if(I2C1STAT == 0x60)
        {
            I2C1CONCLR = (1<<3);
        }

        if(I2C1STAT == 0x80)
        {
            if(last_data == 0x00)
            {
                hour = I2C1DAT;
                hour = bcd_to_dec(hour);
            }
            else if(last_data == 0x01)
            {
                min = I2C1DAT;
                min = bcd_to_dec(min);
            }
            else if(last_data == 0x02)
            {
                sec = I2C1DAT;
                sec = bcd_to_dec(sec);

                store_flash();

                read_flash();
            }

            last_data = I2C1DAT;

            I2C1CONCLR = (1<<3);
        }

        if(I2C1STAT == 0x88)
        {
            uart0_tx_string("NACK\r\n");

            I2C1CONCLR = (1<<3);
        }
    }
}