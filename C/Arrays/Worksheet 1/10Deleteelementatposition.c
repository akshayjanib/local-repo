#include <stdio.h>

void deleteElement(int arr[], int n, int position)
{
    int i;

    for(i = position; i < n - 1; i++)
    {
        arr[i] = arr[i + 1];
    }

    printf("array after deletion: ");

    for(i = 0; i < n - 1; i++)
    {
        printf("%d ", arr[i]);
    }
}

int main()
{
    int arr[100];
    int n, i, position;

    printf("enter the number of elements: ");
    scanf("%d", &n);

    printf("enter the elements: ");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("enter the position to delete: ");
    scanf("%d", &position);

    deleteElement(arr, n, position);

    return 0;
}