#include <stdio.h>

void maximumSum(int arr[], int n, int k)
{
    int i, j;
    int sum;
    int maxSum = 0;

    for(i = 0; i <= n - k; i++)
    {
        sum = 0;

        for(j = i; j < i + k; j++)
        {
            sum = sum + arr[j];
        }

        if(sum > maxSum)
        {
            maxSum = sum;
        }
    }

    printf("maximum sum of %d consecutive elements: %d", k, maxSum);
}

int main()
{
    int arr[100];
    int n, i, k;

    printf("enter the number of elements: ");
    scanf("%d", &n);

    printf("enter the elements: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("enter the value of k: ");
    scanf("%d", &k);

    maximumSum(arr, n, k);

    return 0;
}