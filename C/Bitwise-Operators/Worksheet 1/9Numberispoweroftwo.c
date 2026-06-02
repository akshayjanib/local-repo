#include<stdio.h>

int main()
{
    int num = 63;

    if(num > 0 && (num & (num - 1)) == 0)
    {
        printf("%d is Power of 2\n", num);
    }
    else
    {
        printf("%d is Not Power of 2\n", num);
    }

    return 0;
}