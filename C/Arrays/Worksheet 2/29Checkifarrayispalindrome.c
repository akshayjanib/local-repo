#include <stdio.h>

void checkPalindrome(int arr[], int n)
{
    int i;
    int isPalindrome = 1;

    for(i = 0; i < n / 2; i++)
    {
        if(arr[i] != arr[n - 1 - i])
        {
            isPalindrome = 0;
            break;
        }
    }

    if(isPalindrome == 1)
    {
        printf("the array is a palindrome");
    }
    else
    {
        printf("the array is not a palindrome");
    }
}

int main()
{
    int arr[100];
    int n, i;

    printf("enter the number of elements: ");
    scanf("%d", &n);

    printf("enter the elements: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    checkPalindrome(arr, n);

    return 0;
}