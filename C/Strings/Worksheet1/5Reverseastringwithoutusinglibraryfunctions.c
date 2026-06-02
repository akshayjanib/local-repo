#include <stdio.h>

void reverseString(char str[])
{
    int i, length = 0;
    char temp;

    while(str[length] != '\0')
    {
        length++;
    }

    for(i = 0; i < length / 2; i++)
    {
        temp = str[i];
        str[i] = str[length - 1 - i];
        str[length - 1 - i] = temp;
    }

    printf("reversed string: %s", str);
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    reverseString(str);

    return 0;
}