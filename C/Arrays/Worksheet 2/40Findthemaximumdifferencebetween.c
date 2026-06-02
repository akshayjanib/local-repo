#include <stdio.h>

void findMaximumDifference(int arr[], int n)
{
    int i;
    int minElement = arr[0];
    int maxDifference = arr[1] - arr[0];

    for(i = 1; i < n; i++)
    {
        if(arr[i] - minElement > maxDifference)
        {
            maxDifference = arr[i] - minElement;
        }

        if(arr[i] < minElement)
        {
            minElement = arr[i];
        }
    }

    printf("maximum difference: %d", maxDifference);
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

    findMaximumDifference(arr, n);

    return 0;
}