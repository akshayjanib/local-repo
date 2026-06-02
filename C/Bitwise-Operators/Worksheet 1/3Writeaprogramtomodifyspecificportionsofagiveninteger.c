#include <stdio.h>

void modifyBits(int num, int n)
{
    int bits = sizeof(int) * 8;

    printf("original number = %d\n", num);

    printf("set lsb byte = %d\n", num | 0xFF);

    printf("set msb byte = %d\n", num | (0xFF << (bits - 8)));

    printf("set lsb nibble = %d\n", num | 0x0F);

    printf("set msb nibble = %d\n", num | (0x0F << (bits - 4)));

    printf("set %d bits = %d\n", n, num | ((1 << n) - 1));

    printf("clear %d bits = %d\n", n, num & (~((1 << n) - 1)));

    printf("toggle %d bits = %d\n", n, num ^ ((1 << n) - 1));
}

int main()
{
    int num, n;

    printf("enter a number: ");
    scanf("%d", &num);

    printf("enter number of bits: ");
    scanf("%d", &n);

    modifyBits(num, n);

    return 0;
}