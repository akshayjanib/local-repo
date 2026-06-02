#include <stdio.h>
#include <string.h>

void sortStrings(char str[][20], int n)
{
    int i, j;
    char temp[20];

    for(i = 0; i < n - 1; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(strcmp(str[i], str[j]) > 0)
            {
                strcpy(temp, str[i]);
                strcpy(str[i], str[j]);
                strcpy(str[j], temp);
            }
        }
    }

    printf("sorted array:\n");

    for(i = 0; i < n; i++)
    {
        printf("%s\n", str[i]);
    }
}

int main()
{
    char str[100][20];
    int n, i;

    printf("enter number of strings: ");
    scanf("%d", &n);

    printf("enter the strings:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%s", str[i]);
    }

    sortStrings(str, n);

    return 0;
}