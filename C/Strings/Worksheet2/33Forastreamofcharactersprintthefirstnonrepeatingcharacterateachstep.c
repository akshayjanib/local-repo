#include <stdio.h>

void firstNonRepeating(char str[])
{
    int freq[256] = {0};
    int i, j;

    printf("output: ");

    for(i = 0; str[i] != '\0'; i++)
    {
        freq[str[i]]++;

        for(j = 0; j <= i; j++)
        {
            if(freq[str[j]] == 1)
            {
                printf("%c ", str[j]);
                break;
            }
        }
    }
}

int main()
{
    char str[100];

    printf("enter the stream: ");
    scanf("%s", str);

    firstNonRepeating(str);

    return 0;
}