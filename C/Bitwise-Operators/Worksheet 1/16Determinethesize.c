#include<stdio.h>

int main()
{
    unsigned int num = ~0;

    int count = 0;

    while(num)
    {
        count++;
        num >>= 1;
    }

    printf("Size of Integer : %d bits\n", count);

    return 0;
}