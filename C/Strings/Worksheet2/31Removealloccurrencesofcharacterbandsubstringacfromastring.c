#include <stdio.h>

void removeCharactersAndSubstring(char str[])
{
    int i, j = 0;
    char result[100];

    for(i = 0; str[i] != '\0'; i++)
    {
        if(str[i] == 'b')
        {
            continue;
        }

        if(str[i] == 'a' && str[i + 1] == 'c')
        {
            i++;
            continue;
        }

        result[j] = str[i];
        j++;
    }

    result[j] = '\0';

    printf("output: %s", result);
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    removeCharactersAndSubstring(str);

    return 0;
}