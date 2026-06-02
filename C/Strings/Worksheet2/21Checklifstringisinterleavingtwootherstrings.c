#include<stdio.h>
#include<string.h>

int main()
{
    char s1[100];
    char s2[100];
    char s3[200];

    int i = 0;
    int j = 0;
    int k = 0;

    printf("Enter first string: ");
    scanf("%s", s1);

    printf("Enter second string: ");
    scanf("%s", s2);

    printf("Enter third string: ");
    scanf("%s", s3);

    while(s3[k] != '\0')
    {
        if(s1[i] == s3[k])
        {
            i++;
        }
        else if(s2[j] == s3[k])
        {
            j++;
        }
        else
        {
            printf("False\n");
            return 0;
        }

        k++;
    }

    if(s1[i] == '\0' && s2[j] == '\0')
    {
        printf("True\n");
    }
    else
    {
        printf("False\n");
    }

    return 0;
}