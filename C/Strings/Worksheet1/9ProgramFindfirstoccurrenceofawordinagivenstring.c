#include <stdio.h>

void findWord(char str[], char word[])
{
    int i, j, found;

    for(i = 0; str[i] != '\0'; i++)
    {
        found = 1;

        for(j = 0; word[j] != '\0'; j++)
        {
            if(str[i + j] != word[j])
            {
                found = 0;
                break;
            }
        }

        if(found == 1)
        {
            printf("found at position %d", i);
            return;
        }
    }

    printf("word not found");
}

int main()
{
    char str[100];
    char word[50];

    printf("enter the string: ");
    fgets(str, sizeof(str), stdin);

    printf("enter the word: ");
    scanf("%s", word);

    findWord(str, word);

    return 0;
}
