#include <stdio.h>

void sumEven(int arr[], int n)
{
    int i, sum = 0;

    for(i = 0; i < n; i++)
    {
        if(arr[i] % 2 == 0)
        {
            sum = sum + arr[i];
        }
    }

    printf("sum of even numbers: %d", sum);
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

    sumEven(arr, n);

    return 0;
}