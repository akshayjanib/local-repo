#include<stdio.h>
#include<string.h>

int main()
{
    char str[100];

    int max_len = 0;

    printf("Enter the string: ");

    scanf("%s", str);

    int len = strlen(str);

    for(int i = 0; i < len; i++)
    {
        int visited[256] = {0};

        int count = 0;

        for(int j = i; j < len; j++)
        {
            if(visited[str[j]] == 1)
            {
                break;
            }

            visited[str[j]] = 1;

            count++;
        }

        if(count > max_len)
        {
            max_len = count;
        }
    }

    printf("Length of longest substring: %d\n", max_len);

    return 0;
}