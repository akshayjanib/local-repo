#include <stdio.h>
#include <string.h>

void reverseWords(char str[])
{
    int i;
    int start, end;

    for(i = strlen(str) - 1; i >= 0; i--)
    {
        if(i == 0 || str[i - 1] == ' ')
        {
            start = i;

            end = start;

            while(str[end] != ' ' && str[end] != '\0')
            {
                end++;
            }

            while(start < end)
            {
                printf("%c", str[start]);
                start++;
            }

            printf(" ");
        }
    }
}

int main()
{
    char str[100];

    printf("enter the string: ");
    fgets(str, sizeof(str), stdin);

    str[strcspn(str, "\n")] = '\0';

    reverseWords(str);

    return 0;
}