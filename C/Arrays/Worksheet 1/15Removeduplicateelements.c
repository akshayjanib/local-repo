#include <stdio.h>

void removeDuplicates(int arr[], int n)
{
    int i, j, k;

    for(i = 0; i < n; i++)
    {
        for(j = i + 1; j < n; )
        {
            if(arr[i] == arr[j])
            {
                for(k = j; k < n - 1; k++)
                {
                    arr[k] = arr[k + 1];
                }

                n--;
            }
            else
            {
                j++;
            }
        }
    }

    printf("array after removing duplicates: ");

    for(i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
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

    removeDuplicates(arr, n);

    return 0;
}