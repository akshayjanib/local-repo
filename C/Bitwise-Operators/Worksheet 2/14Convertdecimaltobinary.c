#include<stdio.h>

void print_binary(int num)
{
    if(num)
    {
        print_binary(num>>1);
        printf("%d",num&1);
    }
}

int main()
{
    int num, pos=0;

    printf("Enter the Number: ");
    scanf("%d", &num);

    printf("Binary representation: ");

    print_binary(num);

    printf("\n");

    return 0;
}