#include <stdio.h>

void moveZerosToEnd(int arr[], int n)
{
    int i;
    int temp[100];
    int index = 0;

    for(i = 0; i < n; i++)
    {
        if(arr[i] != 0)
        {
            temp[index] = arr[i];
            index++;
        }
    }

    while(index < n)
    {
        temp[index] = 0;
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
    int n, i;

    printf("enter the number of elements: ");
    scanf("%d", &n);

    printf("enter the elements: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    moveZerosToEnd(arr, n);

    return 0;
}