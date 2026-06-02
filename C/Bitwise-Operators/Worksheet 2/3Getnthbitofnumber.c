#include<stdio.h>

int main()
{
    int num,n;
    printf("Enter the Number: ");
    scanf("%d",&num);
    printf("Enter the bit position: ");
    scanf("%d",&n);
    printf("Bit %d of %d is %d\n",n,num,(num >> (n-1)) & 1);
    return 0;
}