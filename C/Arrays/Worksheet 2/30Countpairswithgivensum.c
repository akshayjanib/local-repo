#include <stdio.h>

void countPairs(int arr[], int n, int sum)
{
    int i, j;
    int count = 0;

    for(i = 0; i < n; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(arr[i] + arr[j] == sum)
            {
                count++;
            }
        }
    }

    printf("number of pairs: %d", count);
}

int main()
{
    int arr[100];
    int n, i, sum;

    printf("enter the number of elements: ");
    scanf("%d", &n);

    printf("enter the elements: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("enter the sum value: ");
    scanf("%d", &sum);

    countPairs(arr, n, sum);

    return 0;
}