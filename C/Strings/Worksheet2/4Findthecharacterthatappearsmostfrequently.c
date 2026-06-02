#include <stdio.h>

void mostFrequentCharacter(char str[])
{
    int i;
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

    printf("'%c'", ch);
}

int main()
{
    char str[100];

    printf("enter the string: ");
    fgets(str, sizeof(str), stdin);

    mostFrequentCharacter(str);

    return 0;
}