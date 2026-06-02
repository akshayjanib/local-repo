#include <stdio.h>

void removeLastOccurrence(char str[], char ch)
{
    int i;
    int index = -1;

    for(i = 0; str[i] != '\0'; i++)
    {
        if(str[i] == ch)
        {
            index = i;
        }
    }

    if(index != -1)
    {
        for(i = index; str[i] != '\0'; i++)
        {
            str[i] = str[i + 1];
        }
    }

    printf("output: %s", str);
}

int main()
{
    char str[100];
    char ch;

    printf("enter the string: ");
    scanf("%s", str);

    printf("enter the character to remove: ");
    scanf(" %c", &ch);

    removeLastOccurrence(str, ch);

    return 0;
}