#include<stdio.h>

int main()
{
    int num, n;

    printf("Enter the Number: ");
    scanf("%d", &num);

    printf("Enter the bit position: ");
    scanf("%d", &n);

    num = num & ~(1 << (n-1));

    printf("Number after clearing bit %d is %d\n", n, num);

    return 0;
}