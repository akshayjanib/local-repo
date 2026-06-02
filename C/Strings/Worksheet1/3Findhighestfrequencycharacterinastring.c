#include <stdio.h>

void highestFrequencyCharacter(char str[])
{
    int i, j;
    int freq[256] = {0};
    int max = 0;
    char ch;

    for(i = 0; str[i] != '\0'; i++)
    {
        freq[str[i]]++;
    }

    for(i = 0; str[i] != '\0'; i++)
    {
        if(freq[str[i]] > max)
        {
            max = freq[str[i]];
            ch = str[i];
        }
    }

    printf("'%c' appears %d times", ch, max);
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    highestFrequencyCharacter(str);

    return 0;
}