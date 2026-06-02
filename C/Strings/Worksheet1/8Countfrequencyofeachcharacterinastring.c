#include <stdio.h>

void countFrequency(char str[])
{
    int i, j;
    int freq[256] = {0};

    for(i = 0; str[i] != '\0'; i++)
    {
        freq[str[i]]++;
    }

    for(i = 0; str[i] != '\0'; i++)
    {
        if(freq[str[i]] != 0)
        {
            printf("%c = %d\n", str[i], freq[str[i]]);
            freq[str[i]] = 0;
        }
    }
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    countFrequency(str);

    return 0;
}