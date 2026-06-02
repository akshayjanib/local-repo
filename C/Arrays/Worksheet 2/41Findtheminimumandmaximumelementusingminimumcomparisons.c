#include <stdio.h>

void findMinMax(int arr[], int n)
{
    int i;
    int min, max;

    if(arr[0] < arr[1])
    {
        min = arr[0];
        max = arr[1];
    }
    else
    {
        min = arr[1];
        max = arr[0];
    }

    for(i = 2; i < n; i++)
    {
        if(arr[i] < min)
        {
            min = arr[i];
        }
        else if(arr[i] > max)
        {
            max = arr[i];
        }
    }

    printf("minimum element is %d\n", min);
    printf("maximum element is %d", max);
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

    findMinMax(arr, n);

    return 0;
}