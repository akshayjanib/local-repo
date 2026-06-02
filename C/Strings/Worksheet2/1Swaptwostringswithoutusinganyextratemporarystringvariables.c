#include <stdio.h>

void swapStrings(char str1[], char str2[])
{
    int i = 0;

    while(str1[i] != '\0' || str2[i] != '\0')
    {
        str1[i] = str1[i] ^ str2[i];
        str2[i] = str1[i] ^ str2[i];
        str1[i] = str1[i] ^ str2[i];

        i++;
    }

    printf("str1 = %s\n", str1);
    printf("str2 = %s", str2);
}

int main()
{
    char str1[100], str2[100];

    printf("enter first string: ");
    scanf("%s", str1);

    printf("enter second string: ");
    scanf("%s", str2);

    swapStrings(str1, str2);

    return 0;
}