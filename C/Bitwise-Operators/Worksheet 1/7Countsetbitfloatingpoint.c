#include<stdio.h>

int main()
{
    float f = 8.12;

    unsigned int *ptr = (unsigned int *)&f;

    unsigned int num = *ptr;

    int count = 0;

    while(num)
    {
        count += num & 1;
        num >>= 1;
    }

    printf("Set Bits in Float Representation : %d\n", count);

    return 0;
}