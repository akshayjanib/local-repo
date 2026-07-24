#include <LPC214x.h>
#include <string.h>

#define RS  (1<<4)
#define RW  (1<<5)
#define EN  (1<<6)

#define GREEN_LED (1<<25)
#define RED_LED   (1<<26)

void delay_ms(unsigned int ms);
void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char data);
void lcd_string(char *str);
void lcd_init(void);
char keypad_scan(void);

char password[] = "4875";
char entered[5];

void delay_ms(unsigned int ms)
{
    unsigned int i,j;

    for(i=0;i<ms;i++)
        for(j=0;j<6000;j++);
}

void lcd_cmd(unsigned char cmd)
{
    IOCLR0 = RS;
    IOCLR0 = RW;

    IOCLR0 = 0xFF << 8;
    IOSET0 = ((unsigned int)cmd << 8);

    IOSET0 = EN;
    delay_ms(2);
    IOCLR0 = EN;

    delay_ms(2);
}

void lcd_data(unsigned char data)
{
    IOSET0 = RS;
    IOCLR0 = RW;

    IOCLR0 = 0xFF << 8;
    IOSET0 = ((unsigned int)data << 8);

    IOSET0 = EN;
    delay_ms(2);
    IOCLR0 = EN;

    delay_ms(2);
}

void lcd_string(char *str)
{
    while(*str)
    {
        lcd_data(*str++);
    }
}

void lcd_init(void)
{
    delay_ms(50);

    lcd_cmd(0x38);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);

    delay_ms(10);
}

char keypad_scan(void)
{
    char key[4][3] =
    {
        {'1','2','3'},
        {'4','5','6'},
        {'7','8','9'},
        {'*','0','#'}
    };

    unsigned int row,col;

    while(1)
    {
        IOSET0 = (1<<20)|(1<<21)|(1<<22)|(1<<23);

        for(row=0; row<4; row++)
        {
            IOSET0 = (1<<20)|(1<<21)|(1<<22)|(1<<23);

            IOCLR0 = (1<<(23-row));

            for(col=0; col<3; col++)
            {
                if(!(IOPIN0 & (1<<(18-col))))
                {
                    delay_ms(20);

                    while(!(IOPIN0 & (1<<(18-col))));

                    return key[row][col];
                }
            }
        }
    }
}

int main(void)
{
    PINSEL0 = 0;
    PINSEL1 = 0;

    IODIR0 |= RS|RW|EN;
    IODIR0 |= (0xFF<<8);

    IODIR0 |= (1<<20)|(1<<21)|(1<<22)|(1<<23);
    IODIR0 &= ~((1<<16)|(1<<17)|(1<<18));

    lcd_init();

    while(1)
    {
        char k = keypad_scan();

        lcd_cmd(0x01);
        lcd_data(k);

        delay_ms(500);
    }
}