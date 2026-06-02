#include<stdio.h>
#include<string.h>

int main()
{
    char text[100];
    char pattern[100];

    int found = 0;

    printf("Enter the text: ");
    scanf(" %[^\n]", text);

    printf("Enter the pattern: ");
    scanf("%s", pattern);

    int text_len = strlen(text);
    int pattern_len = strlen(pattern);

    for(int i = 0; i <= text_len - pattern_len; i++)
    {
        int j;

        for(j = 0; j < pattern_len; j++)
        {
            if(text[i + j] != pattern[j])
            {
                break;
            }
        }

        if(j == pattern_len)
        {
            printf("Pattern found at index %d\n", i);
            found = 1;
        }
    }

    if(!found)
    {
        printf("Pattern not found\n");
    }

    return 0;
}