#include <stdio.h>

void bitOperations(int num, int pos)
{
    int msbPosition = (sizeof(int) * 8) - 1;

    printf("original number = %d\n", num);

    printf("set lsb = %d\n", num | 1);

    printf("clear lsb = %d\n", num & (~1));

    printf("toggle lsb = %d\n", num ^ 1);

    printf("set msb = %d\n", num | (1 << msbPosition));

    printf("clear msb = %d\n", num & (~(1 << msbPosition)));

    printf("toggle msb = %d\n", num ^ (1 << msbPosition));

    printf("set bit at position %d = %d\n", pos, num | (1 << pos));

    printf("clear bit at position %d = %d\n", pos, num & (~(1 << pos)));

    printf("toggle bit at position %d = %d\n", pos, num ^ (1 << pos));
}

int main()
{
    int num, pos;

    printf("enter a number: ");
    scanf("%d", &num);

    printf("enter the bit position: ");
    scanf("%d", &pos);

    bitOperations(num, pos);

    return 0;
}