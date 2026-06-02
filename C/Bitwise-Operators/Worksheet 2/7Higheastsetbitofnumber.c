#include<stdio.h>

int main()
{
    int num, pos=0;

    printf("Enter the Number: ");
    scanf("%d", &num);

    int num1 = num;

    while(num)
    {
        num = num >> 1;
        pos++;
    }

    printf("Highest set bit of %d is at position %d\n", num1, pos-1);

    return 0;
}