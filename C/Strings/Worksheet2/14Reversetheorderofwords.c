#include<stdio.h>
#include<string.h>

int main()
{
    char str[100];
    char words[20][20];

    int i = 0;
    int j = 0;
    int word = 0;

    printf("Enter the sentence: ");

    scanf(" %[^\n]", str);

    while(str[i] != '\0')
    {
        if(str[i] != ' ')
        {
            words[word][j] = str[i];
            j++;
        }
        else
        {
            words[word][j] = '\0';
            word++;
            j = 0;
        }

        i++;
    }

    words[word][j] = '\0';

    printf("Reversed sentence: ");

    for(i = word; i >= 0; i--)
    {
        printf("%s", words[i]);

        if(i != 0)
        {
            printf(" ");
        }
    }

    printf("\n");

    return 0;
}