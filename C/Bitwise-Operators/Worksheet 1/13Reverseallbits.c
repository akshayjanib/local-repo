#include<stdio.h>

int main()
{
    unsigned int num = 20;
    unsigned int reverse = 0;

    int bits = sizeof(num) * 8;

    for(int i = 0; i < bits; i++)
    {
        reverse <<= 1;

        reverse |= (num & 1);

        num >>= 1;
    }

    printf("Reversed Bits Value : %u\n", reverse);

    return 0;
}