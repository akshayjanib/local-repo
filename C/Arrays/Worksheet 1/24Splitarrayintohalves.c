#include <stdio.h>

void splitArray(int arr[], int n)
{
    int i, mid;

    mid = n / 2;

    printf("first half: ");

    for(i = 0; i < mid; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\nsecond half: ");

    for(i = mid; i < n; i++)
    {
        printf("%d ", arr[i]);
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

    splitArray(arr, n);

    return 0;
}