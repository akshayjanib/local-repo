#include <stdio.h>

void toggleCase(char str[])
{
    int i;

    for(i = 0; str[i] != '\0'; i++)
    {
        if(str[i] >= 'A' && str[i] <= 'Z')
        {
            str[i] = str[i] + 32;
        }
        else if(str[i] >= 'a' && str[i] <= 'z')
        {
            str[i] = str[i] - 32;
        }
    }

    printf("output: %s", str);
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    toggleCase(str);

    return 0;
}