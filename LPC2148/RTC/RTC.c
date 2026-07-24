#include <LPC21xx.h>

/* Global Variables */
unsigned char sec,min,hour;
unsigned char data;

/* Function Prototypes */
void delay_ms(unsigned int delay);

void UART0_Init(void);
void UART0_TxChar(char ch);
void UART0_TxString(char *str);
char UART0_RxChar(void);

void I2C0_Init(void);
void i2c_byte_write_frame(unsigned char sa,unsigned char mr,unsigned char data);
unsigned char i2c_byte_read_frame(unsigned char sa,unsigned char mr);

void DS1307_SetTime(void);
void DS1307_ReadTime(void);

void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char data);
void lcd_init(void);
void lcd_string(const char *str);
void lcd_int(int num);

#define SI ((I2CONSET >> 3) & 1)

/* Delay Function */
void delay_ms(unsigned int delay)
{
    int i,j;

    for(i=0;i<delay;i++)
        for(j=0;j<6000;j++);
}

/* UART Functions */
void UART0_Init(void)
{
    PINSEL0 |= 0x00000005;

    U0LCR = 0x83;

    U0DLL = 97;
    U0DLM = 0;

    U0LCR = 0x03;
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

/* LCD Functions */

void lcd_data(unsigned char data1)
{
    unsigned int temp=0;

    IOCLR1 = 0x00FE0000;
    temp = (data1 & 0xF0) << 16;
    IOSET1 = temp;

    IOSET1 = (1<<17);
    IOCLR1 = (1<<18);
    IOSET1 = (1<<19);

    delay_ms(2);

    IOCLR1 = (1<<19);

    IOCLR1 = 0x00FE0000;
    temp = (data1 & 0x0F) << 20;
    IOSET1 = temp;

    IOSET1 = (1<<17);
    IOCLR1 = (1<<18);
    IOSET1 = (1<<19);

    delay_ms(2);

    IOCLR1 = (1<<19);
}

void lcd_cmd(unsigned char cmd)
{
    unsigned int temp=0;

    IOCLR1 = 0x00FE0000;
    temp = (cmd & 0xF0) << 16;
    IOSET1 = temp;

    IOCLR1 = (1<<17);
    IOCLR1 = (1<<18);
    IOSET1 = (1<<19);

    delay_ms(2);

    IOCLR1 = (1<<19);

    IOCLR1 = 0x00FE0000;
    temp = (cmd & 0x0F) << 20;
    IOSET1 = temp;

    IOCLR1 = (1<<17);
    IOCLR1 = (1<<18);
    IOSET1 = (1<<19);

    delay_ms(2);

    IOCLR1 = (1<<19);
}

void lcd_init(void)
{
    IODIR1 = 0x00FE0000;

    PINSEL2 = 0x00000000;

    lcd_cmd(0x02);
    lcd_cmd(0x28);
    lcd_cmd(0x0E);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
    lcd_cmd(0x80);
}

void lcd_string(const char *str)
{
    while(*str)
    {
        lcd_data(*str++);
    }
}

void lcd_int(int num)
{
    char str[10];
    int i,r,j;

    for(i=0;i<4;i++,num/=10)
    {
        r=num%10;
        str[i]=r+48;
    }

    str[i]='\0';

    for(j=i-1;j>=0;j--)
        lcd_data(str[j]);
}

/* I2C Functions */

void I2C0_Init(void)
{
    PINSEL0 |= 0x50;

    I2SCLH = 75;
    I2SCLL = 75;

    I2CONSET = (1<<6);
}

void i2c_byte_write_frame(unsigned char sa,unsigned char mr,unsigned char data1)
{
    I2CONSET = (1<<5);
    I2CONCLR = (1<<3);

    while(SI==0);

    I2CONCLR = (1<<5);

    I2DAT = sa;
    I2CONCLR = (1<<3);
    while(SI==0);

    I2DAT = mr;
    I2CONCLR = (1<<3);
    while(SI==0);

    I2DAT = data1;
    I2CONCLR = (1<<3);
    while(SI==0);

    I2CONSET = (1<<4);
    I2CONCLR = (1<<3);
}

unsigned char i2c_byte_read_frame(unsigned char sa,unsigned char mr)
{
    I2CONSET = (1<<5);
    I2CONCLR = (1<<3);

    while(SI==0);

    I2CONCLR = (1<<5);

    I2DAT = sa;
    I2CONCLR = (1<<3);

    while(SI==0);

    I2DAT = mr;
    I2CONCLR = (1<<3);

    while(SI==0);

    I2CONSET = (1<<5);
    I2CONCLR = (1<<3);

    while(SI==0);

    I2CONCLR = (1<<5);

    I2DAT = sa | 1;
    I2CONCLR = (1<<3);

    while(SI==0);

    I2CONCLR = (1<<3);

    while(SI==0);

    data = I2DAT;

    I2CONSET = (1<<4);
    I2CONCLR = (1<<3);

    return data;
}

/* DS1307 RTC Functions */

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

/* Main Function */

int main(void)
{
    lcd_init();

    UART0_Init();

    I2C0_Init();

    /* Run once then comment */
    DS1307_SetTime();

    while(1)
    {
        DS1307_ReadTime();

        lcd_cmd(0x80);

        lcd_data((hour/0x10)+48);
        lcd_data((hour%0x10)+48);

        UART0_TxChar((hour/0x10)+48);
        UART0_TxChar((hour%0x10)+48);

        lcd_data(':');

        lcd_data((min/0x10)+48);
        lcd_data((min%0x10)+48);

        UART0_TxChar((min/0x10)+48);
        UART0_TxChar((min%0x10)+48);

        lcd_data(':');

        lcd_data((sec/0x10)+48);
        lcd_data((sec%0x10)+48);

        UART0_TxChar((sec/0x10)+48);
        UART0_TxChar((sec%0x10)+48);

        UART0_TxString("\r\n");

        delay_ms(200);
    }
}