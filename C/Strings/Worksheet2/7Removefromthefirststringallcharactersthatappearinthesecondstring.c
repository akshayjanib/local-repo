#include <stdio.h>

void removeCharacters(char str1[], char str2[])
{
    int i, j;
    int found;
    char result[100];
    int k = 0;

    for(i = 0; str1[i] != '\0'; i++)
    {
        found = 0;

        for(j = 0; str2[j] != '\0'; j++)
        {
            if(str1[i] == str2[j])
            {
                found = 1;
                break;
            }
        }

        if(found == 0)
        {
            result[k] = str1[i];
            k++;
        }
    }

    result[k] = '\0';

    printf("output: %s", result);
}

int main()
{
    char str1[100];
    char str2[100];

    printf("enter first string: ");
    fgets(str1, sizeof(str1), stdin);

    printf("enter second string: ");
    scanf("%s", str2);

    removeCharacters(str1, str2);

    return 0;
}