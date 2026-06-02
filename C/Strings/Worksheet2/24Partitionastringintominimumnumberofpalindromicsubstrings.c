#include<stdio.h>
#include<string.h>

int is_palindrome(char str[], int start, int end)
{
    while(start < end)
    {
        if(str[start] != str[end])
        {
            return 0;
        }

        start++;
        end--;
    }

    return 1;
}

int min_partition(char str[], int start, int end)
{
    if(start >= end || is_palindrome(str, start, end))
    {
        return 0;
    }

    int min = 1000;

    for(int i = start; i < end; i++)
    {
        if(is_palindrome(str, start, i))
        {
            int partitions = 1 + min_partition(str, i + 1, end);

            if(partitions < min)
            {
                min = partitions;
            }
        }
    }

    return min;
}

int main()
{
    char str[100];

    printf("Enter the string: ");

    scanf("%s", str);

    int len = strlen(str);

    printf("Minimum palindrome partitions: %d\n",
           min_partition(str, 0, len - 1));

    return 0;
}