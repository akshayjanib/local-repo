#include <stdio.h>
#include <string.h>

void swap(char *a, char *b)
{
    char temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

void printPermutations(char str[], int start, int end)
{
    int i;

    if(start == end)
    {
        printf("%s\n", str);
        return;
    }

    for(i = start; i <= end; i++)
    {
        swap(&str[start], &str[i]);

        printPermutations(str, start + 1, end);

        swap(&str[start], &str[i]);
    }
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    printf("all permutations are:\n");

    printPermutations(str, 0, strlen(str) - 1);

    return 0;
}