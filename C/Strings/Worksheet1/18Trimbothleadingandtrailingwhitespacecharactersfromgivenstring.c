#include <stdio.h>

void trimSpaces(char str[])
{
    int i, start = 0, end = 0;

    while(str[start] == ' ')
    {
        start++;
    }

    while(str[end] != '\0')
    {
        end++;
    }

    end--;

    while(str[end] == ' ')
    {
        end--;
    }

    printf("output: ");

    for(i = start; i <= end; i++)
    {
        printf("%c", str[i]);
    }
}

int main()
{
    char str[100];

    printf("enter the string: ");
    fgets(str, sizeof(str), stdin);

    trimSpaces(str);

    return 0;
}