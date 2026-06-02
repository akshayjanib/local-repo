#include <stdio.h>
#include <string.h>

void findAllOccurrences(char str[], char word[])
{
    int i, j;
    int found;
    int wordLength = strlen(word);

    printf("found at positions: ");

    for(i = 0; str[i] != '\0'; i++)
    {
        found = 1;

        for(j = 0; j < wordLength; j++)
        {
            if(str[i + j] != word[j])
            {
                found = 0;
                break;
            }
        }

        if(found == 1)
        {
            printf("%d ", i);
        }
    }
}

int main()
{
    char str[100];
    char word[50];

    printf("enter the string: ");
    fgets(str, sizeof(str), stdin);

    str[strcspn(str, "\n")] = '\0';

    printf("enter the word to search: ");
    scanf("%s", word);

    findAllOccurrences(str, word);

    return 0;
}