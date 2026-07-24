#include <LPC213x.h>
#include <stdio.h>

/* Global Variables */

unsigned char sec,min,hour;
unsigned char data;
char buf[20];

#define SLAVE_ADDR 0xA0

/* Function Prototypes */

void delay_ms(unsigned int ms);

void uart0_init(void);
void uart0_tx_char(char ch);
void uart0_tx_string(char *ptr);
void uart0_tx_integer(unsigned int num);

void I2C0_Init(void);
void I2C1_Init(void);

void i2c_byte_write_frame(unsigned char sa,unsigned char mr,unsigned char data);
unsigned char i2c_byte_read_frame(unsigned char sa,unsigned char mr);

void I2C1_MasterWrite(unsigned char sa,unsigned char mr,unsigned char data);

void DS1307_SetTime(void);
void DS1307_ReadTime(void);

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
    char b[10];
    int i=0;

    if(num==0)
    {
        uart0_tx_char('0');
        return;
    }

    while(num)
    {
        b[i++] = (num%10)+'0';
        num/=10;
    }

    while(i)
    {
        uart0_tx_char(b[--i]);
    }
}

/* I2C0 (RTC Interface) */

#define SI0 ((I2C0CONSET>>3)&1)

void I2C0_Init(void)
{
    PINSEL0 |= 0x50;

    I2C0SCLH = 75;
    I2C0SCLL = 75;

    I2C0CONSET = (1<<6);
}

/* I2C1 (Master Interface) */

#define SI1 ((I2C1CONSET>>3)&1)

void I2C1_Init(void)
{
    PINSEL0 &= ~((3<<22)|(3<<28));
    PINSEL0 |=  ((3<<22)|(3<<28));

    I2C1SCLH = 75;
    I2C1SCLL = 75;

    I2C1CONSET = (1<<6);
}

/* I2C1 Master Write */

void I2C1_MasterWrite(unsigned char sa,
                      unsigned char mr,
                      unsigned char data1)
{
    I2C1CONSET = (1<<5);
    I2C1CONCLR = (1<<3);

    uart0_tx_string("START\r\n");

    while(SI1==0);

    I2C1CONCLR = (1<<5);

    if(I2C1STAT!=0x08)
        goto exit;

    I2C1DAT = sa;

    I2C1CONCLR = (1<<3);

    uart0_tx_string("SA+W\r\n");

    while(SI1==0);

    I2C1DAT = mr;

    I2C1CONCLR = (1<<3);

    uart0_tx_string("MR\r\n");

    while(SI1==0);

    I2C1DAT = data1;

    I2C1CONCLR = (1<<3);

    uart0_tx_string("DATA\r\n");

    while(SI1==0);

exit:
    I2C1CONSET = (1<<4);
    I2C1CONCLR = (1<<3);
}

/* I2C0 Write Frame */

void i2c_byte_write_frame(unsigned char sa,
                          unsigned char mr,
                          unsigned char data1)
{
    I2C0CONSET=(1<<5);
    I2C0CONCLR=(1<<3);

    while(SI0==0);

    I2C0CONCLR=(1<<5);

    I2C0DAT=sa;
    I2C0CONCLR=(1<<3);

    while(SI0==0);

    I2C0DAT=mr;
    I2C0CONCLR=(1<<3);

    while(SI0==0);

    I2C0DAT=data1;
    I2C0CONCLR=(1<<3);

    while(SI0==0);

    I2C0CONSET=(1<<4);
    I2C0CONCLR=(1<<3);
}

/* I2C0 Read Frame */

unsigned char i2c_byte_read_frame(unsigned char sa,
                                  unsigned char mr)
{
    I2C0CONSET=(1<<5);
    I2C0CONCLR=(1<<3);

    while(SI0==0);

    I2C0CONCLR=(1<<5);

    I2C0DAT=sa;
    I2C0CONCLR=(1<<3);

    while(SI0==0);

    I2C0DAT=mr;
    I2C0CONCLR=(1<<3);

    while(SI0==0);

    I2C0CONSET=(1<<5);
    I2C0CONCLR=(1<<3);

    while(SI0==0);

    I2C0CONCLR=(1<<5);

    I2C0DAT=sa|1;
    I2C0CONCLR=(1<<3);

    while(SI0==0);

    I2C0CONCLR=(1<<3);

    while(SI0==0);

    data=I2C0DAT;

    I2C0CONSET=(1<<4);
    I2C0CONCLR=(1<<3);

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

    I2C1_Init();

    uart0_init();

    DS1307_SetTime();

    uart0_tx_string("Started Master\r\n");

    while(1)
    {
        DS1307_ReadTime();

        I2C1_MasterWrite(SLAVE_ADDR,0x00,hour);

        delay_ms(100);

        I2C1_MasterWrite(SLAVE_ADDR,0x01,min);

        delay_ms(100);

        I2C1_MasterWrite(SLAVE_ADDR,0x02,sec);

        delay_ms(2000);
    }
}