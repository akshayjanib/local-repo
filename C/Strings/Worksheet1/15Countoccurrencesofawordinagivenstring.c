#include <stdio.h>
#include <string.h>

void countWordOccurrences(char str[], char word[])
{
    int i, j;
    int count = 0;
    int found;
    int wordLength = strlen(word);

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
            if((i == 0 || str[i - 1] == ' ') &&
               (str[i + wordLength] == ' ' || str[i + wordLength] == '\0'))
            {
                count++;
            }
        }
    }

    printf("output: %d", count);
}

int main()
{
    char str[100];
    char word[50];

    printf("enter the string: ");
    fgets(str, sizeof(str), stdin);

    str[strcspn(str, "\n")] = '\0';

    printf("enter the word: ");
    scanf("%s", word);

    countWordOccurrences(str, word);

    return 0;
}