#include<stdio.h>

int main()
{
    int num, count = 0, max_count = 0;

    printf("Enter the Number: ");
    scanf("%d", &num);

    for(int i=0;i<32;i++)
    {
        if((num & 1) == 0)
        {
            count++;
        }
        else
        {
            if(count > max_count)
                max_count = count;
            count = 0;
        }
        num = num >> 1;
    }

    printf("Number of leading zeros: %d\n", count);

    return 0;
}