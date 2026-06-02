#include<stdio.h>

int main()
{
    unsigned int num = 0x11111111;

    unsigned int result = ((num >> 24) & 0x000000FF) |
                          ((num >> 8)  & 0x0000FF00) |
                          ((num << 8)  & 0x00FF0000) |
                          ((num << 24) & 0xFF000000);

    printf("Big Endian Equivalent : 0x%X\n", result);

    return 0;
}