#include<stdio.h>

#define SET_BIT(num,n)     (num | (1 << n))
#define CLEAR_BIT(num,n)   (num & ~(1 << n))
#define TOGGLE_BIT(num,n)  (num ^ (1 << n))

int main()
{
    int num = 5; 

    printf("Set Bit    : %d\n", SET_BIT(num,1));
    printf("Clear Bit  : %d\n", CLEAR_BIT(num,1));
    printf("Toggle Bit : %d\n", TOGGLE_BIT(num,1));

    return 0;
}