#include <stdio.h>

void rightRotate(int arr[], int n, int rotate)
{
    int temp[100];
    int i, index = 0;

    for(i = n - rotate; i < n; i++)
    {
        temp[index++] = arr[i];
    }

    for(i = 0; i < n - rotate; i++)
    {
        temp[index++] = arr[i];
    }

    printf("rotated array: ");

    for(i = 0; i < n; i++)
    {
        printf("%d ", temp[i]);
    }
}

int main()
{
    int arr[100];
    int n, i, rotate;

    printf("enter the number of elements: ");
    scanf("%d", &n);

    printf("enter the elements: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("enter rotate value: ");
    scanf("%d", &rotate);

    rightRotate(arr, n, rotate);

    return 0;
}