#include <LPC214x.h>

unsigned char seg_code[10] =
{
    0x3F,   //0
    0x06,   //1
    0x5B,   //2
    0x4F,   //3
    0x66,   //4
    0x6D,   //5
    0x7D,   //6
    0x07,   //7
    0x7F,   //8
    0x6F    //9
};

void delay_ms(unsigned int ms)
{
    unsigned int i,j;

    for(i=0;i<ms;i++)
        for(j=0;j<6000;j++);
}

int main()
{
    int count = 0;

    IODIR0 = 0xFF;               
    IODIR1 &= ~((1<<16)|(1<<17));   

    IOSET0 = seg_code[count];

    while(1)
    {
        IOCLR0 = 0xFF;
        IOSET0 = seg_code[count];

        if(!(IOPIN1 & (1<<16)))
        {
            delay_ms(20);          

            if(!(IOPIN1 & (1<<16)))
            {
                if(count < 9)
                    count++;

                while(!(IOPIN1 & (1<<16)));
            }
        }

        if(!(IOPIN1 & (1<<17)))
        {
            delay_ms(20);

            if(!(IOPIN1 & (1<<17)))
            {
                if(count > 0)
                    count--;

                while(!(IOPIN1 & (1<<17)));
            }
        }
    }
}