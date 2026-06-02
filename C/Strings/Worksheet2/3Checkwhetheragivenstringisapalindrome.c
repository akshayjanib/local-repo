#include <stdio.h>
#include <string.h>

void checkPalindrome(char str[])
{
    int start = 0;
    int end = strlen(str) - 1;
    int isPalindrome = 1;

    while(start < end)
    {
        if(str[start] != str[end])
        {
            isPalindrome = 0;
            break;
        }

        start++;
        end--;
    }

    if(isPalindrome == 1)
    {
        printf("palindrome");
    }
    else
    {
        printf("not palindrome");
    }
}

int main()
{
    char str[100];

    printf("enter the string: ");
    scanf("%s", str);

    checkPalindrome(str);

    return 0;
}