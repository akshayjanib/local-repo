#include <stdio.h>

void lowestFrequencyCharacter(char str[])
{
    int i;
    int freq[256] = {0};
    int min = 100;

    for(i = 0; str[i] != '\0'; i++)
    {
        freq[str[i]]++;
    }

    for(i = 0; str[i] != '\0'; i++)
    {
        if(freq[str[i]] < min)
        {
            min = freq[str[i]];
        }
    }

    printf("characters with lowest frequency: ");

    for(i = 0; str[i] != '\0'; i++)
    {
        if(freq[str[i]] == min)
        {
            printf("'%c' ", str[i]);
            freq[str[i]] = 0;
        }
    }

    printf("appear %d time", min);
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    lowestFrequencyCharacter(str);

    return 0;
}