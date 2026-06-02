#include <stdio.h>

void countWords(char str[])
{
    int i;
    int count = 0;

    for(i = 0; str[i] != '\0'; i++)
    {
        if((i == 0 && str[i] != ' ') || (str[i] != ' ' && str[i - 1] == ' '))
        {
            count++;
        }
    }

    printf("total number of words: %d", count);
}

int main()
{
    char str[100];

    printf("enter the string: ");
    fgets(str, sizeof(str), stdin);

    countWords(str);

    return 0;
}