#include <stdio.h>

void insertElement(int arr[], int n, int element, int position)
{
    int i;

    for(i = n; i >= position; i--)
    {
        arr[i] = arr[i - 1];
    }

    arr[position] = element;

    printf("array after insertion: ");

    for(i = 0; i <= n; i++)
    {
        printf("%d ", arr[i]);
    }
}

int main()
{
    int arr[100];
    int n, i, element, position;

    printf("enter the number of elements: ");
    scanf("%d", &n);

    printf("enter the elements: ");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("enter the element to insert: ");
    scanf("%d", &element);

    printf("enter the position: ");
    scanf("%d", &position);

    insertElement(arr, n, element, position);

    return 0;
}