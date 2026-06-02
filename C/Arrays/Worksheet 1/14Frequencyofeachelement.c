#include <stdio.h>

void frequencyCount(int arr[], int n)
{
    int freq[100] = {0};
    int i;

    for(i = 0; i < n; i++)
    {
        freq[arr[i]]++;
    }

    for(i = 0; i < n; i++)
    {
        if(freq[arr[i]] != 0)
        {
            printf("%d occurs %d time\n", arr[i], freq[arr[i]]);
            freq[arr[i]] = 0;
        }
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

    frequencyCount(arr, n);

    return 0;
}