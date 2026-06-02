#include<stdio.h>

int main()
{
    unsigned int num = 35;

    int count = 0;

    while(num)
    {
        count += num & 1;
        num >>= 1;
    }

    printf("Number of Set Bits : %d\n", count);

    return 0;
}