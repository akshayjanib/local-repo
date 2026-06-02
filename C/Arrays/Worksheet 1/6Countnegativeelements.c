#include <stdio.h>

void countNegative(int arr[], int n)
{
    int i, count = 0;

    for(i = 0; i < n; i++)
    {
        if(arr[i] < 0)
        {
            count++;
        }
    }

    printf("total negative elements: %d", count);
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

    countNegative(arr, n);

    return 0;
}