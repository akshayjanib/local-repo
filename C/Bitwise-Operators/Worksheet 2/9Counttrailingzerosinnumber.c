#include<stdio.h>

int main()
{
    int num, count = 0;

    printf("Enter the Number: ");
    scanf("%d", &num);

    while(num)
    {
        if((num & 1) == 0)
        {
            count++;
        }
        else
        {
            break;
        }
        num = num >> 1;
    }

    printf("Number of trailing zeros: %d\n", count);

    return 0;
}