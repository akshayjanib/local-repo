#include<stdio.h>

unsigned int setbits(unsigned int x, int p, int n, unsigned int y)
{
    unsigned int mask = ((1 << n) - 1);

    return (x & ~(mask << (p - n + 1))) |
           ((y & mask) << (p - n + 1));
}

int main()
{
    unsigned int x = 62;
    unsigned int y = 16;

    int p = 7;
    int n = 10;

    printf("Result : %u\n", setbits(x,p,n,y));

    return 0;
}