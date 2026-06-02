#include <stdio.h>

void findLastOccurrence(char str[], char ch)
{
    int i;
    int position = -1;

    for(i = 0; str[i] != '\0'; i++)
    {
        if(str[i] == ch)
        {
            position = i;
        }
    }

    if(position != -1)
    {
        printf("position: %d", position);
    }
    else
    {
        printf("character not found");
    }
}

int main()
{
    char str[100];
    char ch;

    printf("enter the string: ");
    scanf("%s", str);

    printf("enter the character to find: ");
    scanf(" %c", &ch);

    findLastOccurrence(str, ch);

    return 0;
}