#include<stdio.h>

int main()
{
    int num, pos=0;

    printf("Enter the Number: ");
    scanf("%d", &num);

    int num1 = num;

    while(num)
    {
        pos++;
        if(num & 1)
        {
            break;
        }
        num = num >> 1;
    }

    printf("Lowest set bit of %d is at position %d\n", num1, pos-1);

    return 0;
}