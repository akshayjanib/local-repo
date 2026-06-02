#include <stdio.h>
#include <string.h>

void checkInterleaving(char s1[], char s2[], char s3[])
{
    int i = 0, j = 0, k = 0;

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
            printf("false");
            return;
        }

        k++;
    }

    if(s1[i] == '\0' && s2[j] == '\0')
    {
        printf("true");
    }
    else
    {
        printf("false");
    }
}

int main()
{
    char s1[100], s2[100], s3[200];

    printf("enter first string: ");
    scanf("%s", s1);

    printf("enter second string: ");
    scanf("%s", s2);

    printf("enter third string: ");
    scanf("%s", s3);

    checkInterleaving(s1, s2, s3);

    return 0;
}