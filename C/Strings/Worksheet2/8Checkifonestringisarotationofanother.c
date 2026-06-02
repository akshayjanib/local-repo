#include <stdio.h>
#include <string.h>

void checkRotation(char str1[], char str2[])
{
    char temp[200];

    strcpy(temp, str1);
    strcat(temp, str1);

    if(strstr(temp, str2) != NULL)
    {
        printf("yes");
    }
    else
    {
        printf("no");
    }
}

int main()
{
    char str1[100], str2[100];

    printf("enter first string: ");
    scanf("%s", str1);

    printf("enter second string: ");
    scanf("%s", str2);

    checkRotation(str1, str2);

    return 0;
}