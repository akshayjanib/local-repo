#include <stdio.h>

void findLeaders(int arr[], int n)
{
    int i;
    int maxFromRight;

    maxFromRight = arr[n - 1];

    printf("leader elements: ");
    printf("%d ", maxFromRight);

    for(i = n - 2; i >= 0; i--)
    {
        if(arr[i] > maxFromRight)
        {
            maxFromRight = arr[i];
            printf("%d ", arr[i]);
        }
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

    findLeaders(arr, n);

    return 0;
}