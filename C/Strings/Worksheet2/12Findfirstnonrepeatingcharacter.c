#include<stdio.h>
#include<string.h>

void first_non_repeating(char *str)
{
    int count;

    for(int i = 0; str[i] != '\0'; i++)
    {
        count = 0;

        for(int j = 0; str[j] != '\0'; j++)
        {
            if(str[i] == str[j])
            {
                count++;
            }
        }

        if(count == 1)
        {
            printf("First non-repeating character: '%c'\n", str[i]);
            return;
        }
    }

    printf("No non-repeating character found\n");
}

int main()
{
    char str[100];

    printf("Enter the string: ");
    scanf("%s", str);

    first_non_repeating(str);

    return 0;
}