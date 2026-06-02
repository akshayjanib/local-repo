#include<stdio.h>
#include<string.h>

void interleave(char *str1, char *str2, char *result,
                int i, int j, int index)
{
    if(str1[i] == '\0' && str2[j] == '\0')
    {
        result[index] = '\0';

        printf("%s\n", result);

        return;
    }

    if(str1[i] != '\0')
    {
        result[index] = str1[i];

        interleave(str1, str2, result,
                   i + 1, j, index + 1);
    }

    if(str2[j] != '\0')
    {
        result[index] = str2[j];

        interleave(str1, str2, result,
                   i, j + 1, index + 1);
    }
}

int main()
{
    char str1[100];
    char str2[100];

    char result[200];

    printf("Enter first string: ");
    scanf("%s", str1);

    printf("Enter second string: ");
    scanf("%s", str2);

    printf("Possible interleavings are:\n");

    interleave(str1, str2, result, 0, 0, 0);

    return 0;
}