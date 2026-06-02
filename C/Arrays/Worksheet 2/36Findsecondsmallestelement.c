#include <stdio.h>
#include <limits.h>

void secondSmallest(int arr[], int n)
{
    int i;
    int smallest = INT_MAX;
    int secondSmallest = INT_MAX;

    for(i = 0; i < n; i++)
    {
        if(arr[i] < smallest)
        {
            secondSmallest = smallest;
            smallest = arr[i];
        }
        else if(arr[i] < secondSmallest && arr[i] != smallest)
        {
            secondSmallest = arr[i];
        }
    }

    printf("second smallest element is %d", secondSmallest);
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

    secondSmallest(arr, n);

    return 0;
}