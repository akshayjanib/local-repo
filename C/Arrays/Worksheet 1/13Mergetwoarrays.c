#include <stdio.h>

void mergeArray(int arr1[], int n1, int arr2[], int n2)
{
    int arr3[200];
    int i, j;

    for(i = 0; i < n1; i++)
    {
        arr3[i] = arr1[i];
    }

    for(j = 0; j < n2; j++)
    {
        arr3[i + j] = arr2[j];
    }

    printf("merged array: ");

    for(i = 0; i < n1 + n2; i++)
    {
        printf("%d ", arr3[i]);
    }
}

int main()
{
    int arr1[100], arr2[100];
    int n1, n2, i;

    printf("enter the number of elements in array 1: ");
    scanf("%d", &n1);

    printf("enter the elements of array 1: ");

    for(i = 0; i < n1; i++)
    {
        scanf("%d", &arr1[i]);
    }

    printf("enter the number of elements in array 2: ");
    scanf("%d", &n2);

    printf("enter the elements of array 2: ");

    for(i = 0; i < n2; i++)
    {
        scanf("%d", &arr2[i]);
    }

    mergeArray(arr1, n1, arr2, n2);

    return 0;
}