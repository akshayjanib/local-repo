#include <stdio.h>

void countPrimes(int arr[], int n)
{
    int i, j, isPrime, count = 0;

    printf("primes: ");

    for(i = 0; i < n; i++)
    {
        if(arr[i] < 2)
        {
            continue;
        }

        isPrime = 1;

        for(j = 2; j <= arr[i] / 2; j++)
        {
            if(arr[i] % j == 0)
            {
                isPrime = 0;
                break;
            }
        }

        if(isPrime == 1)
        {
            printf("%d ", arr[i]);
            count++;
        }
    }

    printf("\ncount: %d", count);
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

    countPrimes(arr, n);

    return 0;
}