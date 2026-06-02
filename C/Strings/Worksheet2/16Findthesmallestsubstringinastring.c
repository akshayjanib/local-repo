#include<stdio.h>
#include<string.h>

int contains_all(char *sub, char *str2)
{
    int found;

    for(int i = 0; str2[i] != '\0'; i++)
    {
        found = 0;

        for(int j = 0; sub[j] != '\0'; j++)
        {
            if(str2[i] == sub[j])
            {
                found = 1;
                break;
            }
        }

        if(!found)
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    char str1[100];
    char str2[100];

    char smallest[100];

    int min_len = 1000;

    printf("Enter first string: ");
    scanf(" %[^\n]", str1);

    printf("Enter second string: ");
    scanf("%s", str2);

    int len = strlen(str1);

    for(int i = 0; i < len; i++)
    {
        char temp[100];
        int index = 0;

        for(int j = i; j < len; j++)
        {
            temp[index] = str1[j];
            index++;
            temp[index] = '\0';

            if(contains_all(temp, str2))
            {
                if(strlen(temp) < min_len)
                {
                    min_len = strlen(temp);
                    strcpy(smallest, temp);
                }

                break;
            }
        }
    }

    printf("Smallest substring: %s\n", smallest);

    return 0;
}