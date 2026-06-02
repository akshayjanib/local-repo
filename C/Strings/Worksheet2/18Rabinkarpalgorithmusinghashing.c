#include<stdio.h>
#include<string.h>

#define PRIME 101

int main()
{
    char text[100];
    char pattern[100];

    int text_hash = 0;
    int pattern_hash = 0;

    int text_len;
    int pattern_len;

    printf("Enter the text: ");
    scanf("%s", text);

    printf("Enter the pattern: ");
    scanf("%s", pattern);

    text_len = strlen(text);
    pattern_len = strlen(pattern);

    for(int i = 0; i < pattern_len; i++)
    {
        pattern_hash += pattern[i];
        text_hash += text[i];
    }

    for(int i = 0; i <= text_len - pattern_len; i++)
    {
        if(pattern_hash == text_hash)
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
            }
        }

        if(i < text_len - pattern_len)
        {
            text_hash = text_hash - text[i] + text[i + pattern_len];
        }
    }

    return 0;
}