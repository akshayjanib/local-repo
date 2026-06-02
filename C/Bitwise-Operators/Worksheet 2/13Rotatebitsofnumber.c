#include<stdio.h>
#include<stdint.h>

int main()
{
    uint8_t num, rot;

    printf("Enter the Number: ");
    scanf("%hhd", &num);

    printf("Enter the rotate left by: ");
    scanf("%hhd",&rot);

    for(int i=0;i<rot;i++)
    {
        uint8_t bit = num & 0x80;
        num = (num << 1) | bit;
    }

    printf("Result after rotation: %hhu\n", num);

    return 0;
}