#include <stdio.h>
#include <string.h>

void removeAdjacentDuplicates(char str[])
{
    int i, j;
    int changed;

    do
    {
        changed = 0;
        char temp[100];
        j = 0;

        for(i = 0; str[i] != '\0'; i++)
        {
            if(str[i] == str[i + 1])
            {
                changed = 1;

                while(str[i] == str[i + 1])
                {
                    i++;
                }
            }
            else
            {
                temp[j] = str[i];
                j++;
            }
        }

        temp[j] = '\0';

        strcpy(str, temp);

    } while(changed);

    printf("output: %s", str);
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    removeAdjacentDuplicates(str);

    return 0;
}