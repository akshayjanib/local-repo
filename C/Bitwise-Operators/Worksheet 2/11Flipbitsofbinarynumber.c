#include<stdio.h>
#include<stdint.h>

int main()
{
    uint8_t num;

    printf("Enter the Number: ");
    scanf("%hhd", &num);

    num = ~num;

    printf("Flipped bits: %hhu\n", num);

    return 0;
}