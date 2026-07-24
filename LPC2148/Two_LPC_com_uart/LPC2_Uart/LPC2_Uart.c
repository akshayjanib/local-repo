#include <LPC21xx.h>

/* Global Variables */

unsigned char sec,min,hour;
unsigned char data;

/* Function Prototypes */

void delay_ms(unsigned int ms);

void uart0_init(void);
void uart0_tx_char(char ch);
void uart0_tx_string(char *ptr);
void uart0_tx_integer(unsigned int num);

void I2C0_Init(void);
void i2c_byte_write_frame(unsigned char sa,unsigned char mr,unsigned char data);
unsigned char i2c_byte_read_frame(unsigned char sa,unsigned char mr);

void DS1307_SetTime(void);
void DS1307_ReadTime(void);

/* Delay Function */

void delay_ms(unsigned int ms)
{
    T0PC = 0;
    T0PR = 15000 - 1;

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

    while(num > 0)
    {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }

    while(i)
    {
        uart0_tx_char(buf[--i]);
    }
}

/* I2C Functions */

#define SI ((I2CONSET >> 3) & 1)

void I2C0_Init(void)
{
    PINSEL0 |= 0x50;

    I2SCLH = 75;
    I2SCLL = 75;

    I2CONSET = (1 << 6);
}

void i2c_byte_write_frame(unsigned char sa,
                          unsigned char mr,
                          unsigned char data1)
{
    I2CONSET = (1<<5);
    I2CONCLR = (1<<3);

    while(SI == 0);

    I2CONCLR = (1<<5);

    if(I2STAT != 0x08)
    {
        uart0_tx_string("wERR:start\r\n");
        goto exit;
    }

    I2DAT = sa;
    I2CONCLR = (1<<3);

    while(SI == 0);

    if(I2STAT == 0x20)
    {
        uart0_tx_string("wERR:sa+w\r\n");
        goto exit;
    }

    I2DAT = mr;
    I2CONCLR = (1<<3);

    while(SI == 0);

    if(I2STAT == 0x30)
    {
        uart0_tx_string("wERR:mr\r\n");
        goto exit;
    }

    I2DAT = data1;
    I2CONCLR = (1<<3);

    while(SI == 0);

    if(I2STAT == 0x30)
    {
        uart0_tx_string("wERR:data\r\n");
        goto exit;
    }

exit:

    I2CONSET = (1<<4);
    I2CONCLR = (1<<3);
}

unsigned char i2c_byte_read_frame(unsigned char sa,
                                  unsigned char mr)
{
    I2CONSET = (1<<5);
    I2CONCLR = (1<<3);

    while(SI == 0);

    I2CONCLR = (1<<5);

    if(I2STAT != 0x08)
    {
        uart0_tx_string("ERR:start\r\n");
        goto exit;
    }

    I2DAT = sa;
    I2CONCLR = (1<<3);

    while(SI == 0);

    if(I2STAT == 0x20)
    {
        uart0_tx_string("ERR:sa+w\r\n");
        goto exit;
    }

    I2DAT = mr;
    I2CONCLR = (1<<3);

    while(SI == 0);

    if(I2STAT == 0x30)
    {
        uart0_tx_string("ERR:mr\r\n");
        goto exit;
    }

    I2CONSET = (1<<5);
    I2CONCLR = (1<<3);

    while(SI == 0);

    I2CONCLR = (1<<5);

    if(I2STAT != 0x10)
    {
        uart0_tx_string("ERR:restart\r\n");
        goto exit;
    }

    I2DAT = sa | 1;
    I2CONCLR = (1<<3);

    while(SI == 0);

    if(I2STAT == 0x48)
    {
        uart0_tx_string("ERR:sa+r\r\n");
        goto exit;
    }

    I2CONCLR = (1<<3);

    while(SI == 0);

    data = I2DAT;

exit:

    I2CONSET = (1<<4);
    I2CONCLR = (1<<3);

    return data;
}

/* DS1307 Functions */

void DS1307_SetTime(void)
{
    i2c_byte_write_frame(0xD0,0x00,0x00);
    i2c_byte_write_frame(0xD0,0x01,0x59);
    i2c_byte_write_frame(0xD0,0x02,0x23);
}

void DS1307_ReadTime(void)
{
    sec  = i2c_byte_read_frame(0xD0,0x00);
    min  = i2c_byte_read_frame(0xD0,0x01);
    hour = i2c_byte_read_frame(0xD0,0x02);
}

/* Main */

int main(void)
{
    I2C0_Init();

    uart0_init();

    /* Run once then comment if needed */
    DS1307_SetTime();

    while(1)
    {
        DS1307_ReadTime();

        uart0_tx_char((hour / 0x10) + '0');
        uart0_tx_char((hour % 0x10) + '0');

        uart0_tx_char(':');

        uart0_tx_char((min / 0x10) + '0');
        uart0_tx_char((min % 0x10) + '0');

        uart0_tx_char(':');

        uart0_tx_char((sec / 0x10) + '0');
        uart0_tx_char((sec % 0x10) + '0');

        uart0_tx_string("\r\n");

        delay_ms(2000);
    }
}