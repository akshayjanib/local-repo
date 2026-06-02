#include<stdio.h>
#include<string.h>

void sort_string(char str[])
{
    int len = strlen(str);

    for(int i = 0; i < len - 1; i++)
    {
        for(int j = i + 1; j < len; j++)
        {
            if(str[i] > str[j])
            {
                char temp = str[i];
                str[i] = str[j];
                str[j] = temp;
            }
        }
    }
}

int main()
{
    int size;

    printf("Enter number of words: ");
    scanf("%d", &size);

    char str[size][100];
    char sorted[size][100];

    printf("Enter the words:\n");

    for(int i = 0; i < size; i++)
    {
        scanf("%s", str[i]);

        strcpy(sorted[i], str[i]);

        sort_string(sorted[i]);
    }

    int printed[size];

    for(int i = 0; i < size; i++)
    {
        printed[i] = 0;
    }

    printf("Grouped anagrams are:\n");

    for(int i = 0; i < size; i++)
    {
        if(printed[i] == 1)
        {
            continue;
        }

        printf("%s ", str[i]);

        printed[i] = 1;

        for(int j = i + 1; j < size; j++)
        {
            if(strcmp(sorted[i], sorted[j]) == 0)
            {
                printf("%s ", str[j]);

                printed[j] = 1;
            }
        }

        printf("\n");
    }

    return 0;
}