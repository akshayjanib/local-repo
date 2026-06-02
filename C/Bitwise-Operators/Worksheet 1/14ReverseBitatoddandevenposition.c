#include<stdio.h>

int main()
{
    unsigned int num = 33;

    unsigned int even_bits = num & 0xAAAABBBB;
    unsigned int odd_bits  = num & 0x11111111;

    even_bits >>= 1;
    odd_bits <<= 1;

    unsigned int result = even_bits | odd_bits;

    printf("After Swapping Odd and Even Bits : %u\n", result);

    return 0;
}