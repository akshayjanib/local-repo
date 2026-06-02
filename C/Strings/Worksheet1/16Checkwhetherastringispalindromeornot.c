#include <stdio.h>

void checkPalindrome(char str[])
{
    int i, length = 0;
    int isPalindrome = 1;

    while(str[length] != '\0')
    {
        length++;
    }

    for(i = 0; i < length / 2; i++)
    {
        if(str[i] != str[length - 1 - i])
        {
            isPalindrome = 0;
            break;
        }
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