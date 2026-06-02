#include<stdio.h>
#include<stdint.h>

int main()
{
    uint8_t num, zeros_count = 0, ones_count = 0;

    printf("Enter the Number: ");
    scanf("%hhd", &num);

    for(int i=0;i<8;i++)
    {
        if((num & (1<<i)))
        {
            ones_count++;
        }
        else
        {
            zeros_count++;
        }
    }

    printf("Number of ones: %hhu, Number of zeros: %hhu\n", ones_count,zeros_count);

    return 0;
}