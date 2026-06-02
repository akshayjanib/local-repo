#include <stdio.h>

void repeatedCharacters(char str[])
{
    int i;
    int freq[256] = {0};
    int printed[256] = {0};

    for(i = 0; str[i] != '\0'; i++)
    {
        freq[str[i]]++;
    }

    printf("output: ");

    for(i = 0; str[i] != '\0'; i++)
    {
        if(freq[str[i]] > 1 && printed[str[i]] == 0)
        {
            printf("%c ", str[i]);
            printed[str[i]] = 1;
        }
    }
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    repeatedCharacters(str);

    return 0;
}