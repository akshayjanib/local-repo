#include<stdio.h>

int main()
{
    int A = 40;
    int B = 50;

    int xor = A ^ B;

    int count = 0;

    while(xor)
    {
        count += xor & 1;
        xor >>= 1;
    }

    printf("Bits to be Flipped : %d\n", count);

    return 0;
}