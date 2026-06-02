#include<stdio.h>
#include<string.h>

int main()
{
    char str1[100];
    char str2[100];

    int count1[256] = {0};
    int count2[256] = {0};

    int flag = 1;

    printf("Enter first string: ");
    scanf("%s", str1);

    printf("Enter second string: ");
    scanf("%s", str2);

    if(strlen(str1) != strlen(str2))
    {
        printf("False\n");
        return 0;
    }

    for(int i = 0; str1[i] != '\0'; i++)
    {
        count1[str1[i]]++;
        count2[str2[i]]++;
    }

    for(int i = 0; i < 256; i++)
    {
        if(count1[i] != count2[i])
        {
            flag = 0;
            break;
        }
    }

    if(flag)
    {
        printf("True\n");
    }
    else
    {
        printf("False\n");
    }

    return 0;
}