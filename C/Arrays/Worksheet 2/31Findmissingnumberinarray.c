#include <stdio.h>

void findMissingNumber(int arr[], int n)
{
    int i;
    int totalSum = 0;
    int arraySum = 0;
    int missingNumber;

    for(i = 1; i <= n + 1; i++)
    {
        totalSum = totalSum + i;
    }

    for(i = 0; i < n; i++)
    {
        arraySum = arraySum + arr[i];
    }

    missingNumber = totalSum - arraySum;

    printf("missing number is: %d", missingNumber);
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

    findMissingNumber(arr, n);

    return 0;
}