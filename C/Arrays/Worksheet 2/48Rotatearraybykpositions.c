#include <stdio.h>

void rotateArray(int arr[], int n, int k)
{
    int temp[100];
    int i, index = 0;

    for(i = n - k; i < n; i++)
    {
        temp[index] = arr[i];
        index++;
    }

    for(i = 0; i < n - k; i++)
    {
        temp[index] = arr[i];
        index++;
    }

    printf("output: ");

    for(i = 0; i < n; i++)
    {
        printf("%d ", temp[i]);
    }
}

int main()
{
    int arr[100];
    int n, i, k;

    printf("enter the number of elements: ");
    scanf("%d", &n);

    printf("enter the elements: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("enter the value of k: ");
    scanf("%d", &k);

    rotateArray(arr, n, k);

    return 0;
}