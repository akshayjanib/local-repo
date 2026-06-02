#include<stdio.h>
#include<string.h>

int wildcard_match(char pattern[], char str[])
{
    int i = 0;
    int j = 0;

    while(pattern[i] != '\0' && str[j] != '\0')
    {
        if(pattern[i] == str[j] || pattern[i] == '?')
        {
            i++;
            j++;
        }
        else if(pattern[i] == '*')
        {
            if(pattern[i + 1] == '\0')
            {
                return 1;
            }

            while(str[j] != '\0' && str[j] != pattern[i + 1])
            {
                j++;
            }

            i++;
        }
        else
        {
            return 0;
        }
    }

    while(pattern[i] == '*')
    {
        i++;
    }

    if(pattern[i] == '\0' && str[j] == '\0')
    {
        return 1;
    }

    return 0;
}

int main()
{
    char pattern[100];
    char str[100];

    printf("Enter the pattern: ");
    scanf("%s", pattern);

    printf("Enter the string: ");
    scanf("%s", str);

    if(wildcard_match(pattern, str))
    {
        printf("Match\n");
    }
    else
    {
        printf("Not Match\n");
    }

    return 0;
}