#include <stdio.h>
#include <stdlib.h>

void findClosestToZero(int arr[], int n)
{
    int i, j;
    int minSum = abs(arr[0] + arr[1]);
    int first = arr[0];
    int second = arr[1];
    int currentSum;

    for(i = 0; i < n; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            currentSum = abs(arr[i] + arr[j]);

            if(currentSum < minSum)
            {
                minSum = currentSum;
                first = arr[i];
                second = arr[j];
            }
        }
    }

    printf("pair whose sum is closest to zero: %d %d", first, second);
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

    findClosestToZero(arr, n);

    return 0;
}