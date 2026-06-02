#include<stdio.h>
#include<string.h>

int main()
{
    char str[100];

    int start = 0;
    int max_len = 1;

    printf("Enter the string: ");

    scanf("%s", str);

    int len = strlen(str);

    for(int i = 0; i < len; i++)
    {
        for(int j = i; j < len; j++)
        {
            int left = i;
            int right = j;
            int palindrome = 1;

            while(left < right)
            {
                if(str[left] != str[right])
                {
                    palindrome = 0;
                    break;
                }

                left++;
                right--;
            }

            if(palindrome)
            {
                int current_len = j - i + 1;

                if(current_len > max_len)
                {
                    max_len = current_len;
                    start = i;
                }
            }
        }
    }

    printf("Longest palindromic substring: ");

    for(int i = start; i < start + max_len; i++)
    {
        printf("%c", str[i]);
    }

    printf("\n");

    return 0;
}