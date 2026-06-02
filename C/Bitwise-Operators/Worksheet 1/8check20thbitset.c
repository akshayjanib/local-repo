#include<stdio.h>

int main()
{
    unsigned int num = 10485;

    int count = 0;

    unsigned int temp = num;

    while(temp)
    {
        count += temp & 1;
        temp >>= 1;
    }

    printf("Set Bits Count : %d\n", count);

    if(num & (1 << 20))
    {
        printf("20th Bit is Set\n");
    }
    else
    {
        printf("20th Bit is Not Set\n");
    }

    return 0;
}