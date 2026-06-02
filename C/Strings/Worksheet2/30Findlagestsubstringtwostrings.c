#include<stdio.h>
#include<string.h>

int main()
{
    char str1[100];
    char str2[100];

    char longest[100];

    int max_len = 0;

    printf("Enter first string: ");
    scanf("%s", str1);

    printf("Enter second string: ");
    scanf("%s", str2);

    int len1 = strlen(str1);
    int len2 = strlen(str2);

    for(int i = 0; i < len1; i++)
    {
        for(int j = 0; j < len2; j++)
        {
            int k = 0;

            while(str1[i + k] != '\0' &&
                  str2[j + k] != '\0' &&
                  str1[i + k] == str2[j + k])
            {
                k++;
            }

            if(k > max_len)
            {
                max_len = k;

                strncpy(longest, &str1[i], k);

                longest[k] = '\0';
            }
        }
    }

    printf("Longest common substring: %s\n", longest);

    return 0;
}