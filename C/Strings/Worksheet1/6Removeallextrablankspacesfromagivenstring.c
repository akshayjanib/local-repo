#include <stdio.h>

void removeExtraSpaces(char str[])
{
    int i, j = 0;
    char result[100];

    for(i = 0; str[i] == ' '; i++);

    while(str[i] != '\0')
    {
        if(str[i] == ' ' && str[i + 1] == ' ')
        {
            i++;
            continue;
        }

        result[j] = str[i];
        j++;
        i++;
    }

    if(result[j - 1] == ' ')
    {
        j--;
    }

    result[j] = '\0';

    printf("output: %s", result);
}

int main()
{
    char str[100];

    printf("enter the string: ");
    fgets(str, sizeof(str), stdin);

    removeExtraSpaces(str);

    return 0;
}