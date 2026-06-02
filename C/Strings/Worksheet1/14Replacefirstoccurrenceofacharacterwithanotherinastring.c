#include <stdio.h>

void replaceFirstOccurrence(char str[], char oldChar, char newChar)
{
    int i;

    for(i = 0; str[i] != '\0'; i++)
    {
        if(str[i] == oldChar)
        {
            str[i] = newChar;
            break;
        }
    }

    printf("output: %s", str);
}

int main()
{
    char str[100];
    char oldChar, newChar;

    printf("enter the string: ");
    scanf("%s", str);

    printf("enter the character to replace: ");
    scanf(" %c", &oldChar);

    printf("enter the new character: ");
    scanf(" %c", &newChar);

    replaceFirstOccurrence(str, oldChar, newChar);

    return 0;
}