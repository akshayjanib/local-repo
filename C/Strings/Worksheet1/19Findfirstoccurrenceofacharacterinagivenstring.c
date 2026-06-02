#include <stdio.h>

void findFirstOccurrence(char str[], char ch)
{
    int i;

    for(i = 0; str[i] != '\0'; i++)
    {
        if(str[i] == ch)
        {
            printf("position: %d", i);
            return;
        }
    }

    printf("character not found");
}

int main()
{
    char str[100];
    char ch;

    printf("enter the string: ");
    scanf("%s", str);

    printf("enter the character to find: ");
    scanf(" %c", &ch);

    findFirstOccurrence(str, ch);

    return 0;
}