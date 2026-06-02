#include <stdio.h>

void countOccurrences(int arr[], int n, int number)
{
    int i;
    int count = 0;

    for(i = 0; i < n; i++)
    {
        if(arr[i] == number)
        {
            count++;
        }
    }

    printf("number %d occurs %d times", number, count);
}

int main()
{
    int arr[100];
    int n, i, number;

    printf("enter the number of elements: ");
    scanf("%d", &n);

    printf("enter the elements: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("enter the number to count: ");
    scanf("%d", &number);

    countOccurrences(arr, n, number);

    return 0;
}