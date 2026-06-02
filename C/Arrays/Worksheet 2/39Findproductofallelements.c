#include <stdio.h>

void findProduct(int arr[], int n)
{
    int i;
    int product = 1;

    for(i = 0; i < n; i++)
    {
        product = product * arr[i];
    }

    printf("product: %d", product);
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

    findProduct(arr, n);

    return 0;
}