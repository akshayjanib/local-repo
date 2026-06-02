#include <stdio.h>

void rearrangeArray(int arr[], int n)
{
    int positive[100], negative[100];
    int p = 0, neg = 0;
    int i, j = 0, k = 0;

    for(i = 0; i < n; i++)
    {
        if(arr[i] < 0)
        {
            negative[neg] = arr[i];
            neg++;
        }
        else
        {
            positive[p] = arr[i];
            p++;
        }
    }

    printf("rearranged array: ");

    while(j < neg && k < p)
    {
        printf("%d ", negative[j]);
        j++;

        printf("%d ", positive[k]);
        k++;
    }

    while(j < neg)
    {
        printf("%d ", negative[j]);
        j++;
    }

    while(k < p)
    {
        printf("%d ", positive[k]);
        k++;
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

    rearrangeArray(arr, n);

    return 0;
}