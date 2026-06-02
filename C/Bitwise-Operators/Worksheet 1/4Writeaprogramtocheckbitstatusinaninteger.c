#include <stdio.h>

void checkBitStatus(int num, int n)
{
    int bits = sizeof(int) * 8;

    if(num & 1)
    {
        printf("lsb is set\n");
    }
    else
    {
        printf("lsb is not set\n");
    }

    if(num & (1 << (bits - 1)))
    {
        printf("msb is set\n");
    }
    else
    {
        printf("msb is not set\n");
    }

    if(num & (1 << n))
    {
        printf("bit at position %d is set\n", n);
    }
    else
    {
        printf("bit at position %d is not set\n", n);
    }
}

int main()
{
    int num, n;

    printf("enter a number: ");
    scanf("%d", &num);

    printf("enter bit position: ");
    scanf("%d", &n);

    checkBitStatus(num, n);

    return 0;
}