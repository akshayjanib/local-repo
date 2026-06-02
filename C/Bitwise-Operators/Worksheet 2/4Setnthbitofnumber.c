#include<stdio.h>

int main()
{
    int num, n;

    printf("Enter the Number: ");
    scanf("%d", &num);

    printf("Enter the bit position: ");
    scanf("%d", &n);

    num = num | (1 << n);

    printf("Number after setting bit %d is %d\n", n, num);

    return 0;
}