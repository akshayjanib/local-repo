#include<stdio.h>
#include<string.h>

void bad_character_table(char *pattern, int badchar[])
{
    for(int i = 0; i < 256; i++)
    {
        badchar[i] = -1;
    }

    for(int i = 0; pattern[i] != '\0'; i++)
    {
        badchar[(int)pattern[i]] = i;
    }
}

int main()
{
    char text[100];
    char pattern[100];

    int badchar[256];

    printf("Enter the text: ");
    scanf(" %[^\n]", text);

    printf("Enter the pattern: ");
    scanf("%s", pattern);

    int text_len = strlen(text);
    int pattern_len = strlen(pattern);

    bad_character_table(pattern, badchar);

    int shift = 0;

    while(shift <= text_len - pattern_len)
    {
        int j = pattern_len - 1;

        while(j >= 0 && pattern[j] == text[shift + j])
        {
            j--;
        }

        if(j < 0)
        {
            printf("Pattern found at index %d\n", shift);

            shift += (shift + pattern_len < text_len) ?
                     pattern_len - badchar[text[shift + pattern_len]] : 1;
        }
        else
        {
            int move = j - badchar[text[shift + j]];

            if(move > 1)
            {
                shift += move;
            }
            else
            {
                shift += 1;
            }
        }
    }

    return 0;
}