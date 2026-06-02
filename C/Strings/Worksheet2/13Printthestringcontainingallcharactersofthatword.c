#include<stdio.h>
#include<string.h>

int check_string(char *str, char *word)
{
    int found;

    for(int i = 0; word[i] != '\0'; i++)
    {
        found = 0;

        for(int j = 0; str[j] != '\0'; j++)
        {
            if(word[i] == str[j])
            {
                found = 1;
                break;
            }
        }

        if(!found)
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    int size;

    char word[100];

    printf("Enter the word: ");
    scanf("%s", word);

    printf("Enter number of strings: ");
    scanf("%d", &size);

    char str[size][100];

    printf("Enter the strings:\n");

    for(int i = 0; i < size; i++)
    {
        scanf("%s", str[i]);
    }

    printf("Strings containing all characters are:\n");

    for(int i = 0; i < size; i++)
    {
        if(check_string(str[i], word))
        {
            printf("%s\n", str[i]);
        }
    }

    return 0;
}