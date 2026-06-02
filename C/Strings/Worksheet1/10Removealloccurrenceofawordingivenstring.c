#include <stdio.h>
#include <string.h>

void removeWord(char str[], char word[])
{
    int i, j, k;
    int wordLength = strlen(word);

    for(i = 0; str[i] != '\0'; )
    {
        int found = 1;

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
            for(k = i; str[k + wordLength] != '\0'; k++)
            {
                str[k] = str[k + wordLength];
            }

            str[k] = '\0';

            if(str[i] == ' ')
            {
                for(k = i; str[k + 1] != '\0'; k++)
                {
                    str[k] = str[k + 1];
                }

                str[k] = '\0';
            }
        }
        else
        {
            i++;
        }
    }

    printf("output: %s", str);
}

int main()
{
    char str[100];
    char word[50];

    printf("enter the string: ");
    fgets(str, sizeof(str), stdin);

    str[strcspn(str, "\n")] = '\0';

    printf("enter the word to remove: ");
    scanf("%s", word);

    removeWord(str, word);

    return 0;
}