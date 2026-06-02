#include<stdio.h>

int main()
{
    int num;
    printf("Enter the Number: ");
    scanf("%d",&num);
    if(num & 0x80)
        printf("MSB of %d  is set (1)\n",num);
    else
        printf("MSB of %d  is clear (0)\n",num);
    return 0;
}