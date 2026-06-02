#include <stdio.h>

void removeRepeatedCharacters(char str[])
{
    int i, j;
    int visited[256] = {0};

    printf("output: ");

    for(i = 0; str[i] != '\0'; i++)
    {
        if(visited[str[i]] == 0)
        {
            printf("%c", str[i]);
            visited[str[i]] = 1;
        }
    }
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    removeRepeatedCharacters(str);

    return 0;
}