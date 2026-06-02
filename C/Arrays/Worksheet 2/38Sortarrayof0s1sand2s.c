#include <stdio.h>

void sortArray(int arr[], int n)
{
    int i;
    int count0 = 0, count1 = 0, count2 = 0;

    for(i = 0; i < n; i++)
    {
        if(arr[i] == 0)
        {
            count0++;
        }
        else if(arr[i] == 1)
        {
            count1++;
        }
        else if(arr[i] == 2)
        {
            count2++;
        }
    }

    i = 0;

    while(count0 > 0)
    {
        arr[i] = 0;
        i++;
        count0--;
    }

    while(count1 > 0)
    {
        arr[i] = 1;
        i++;
        count1--;
    }

    while(count2 > 0)
    {
        arr[i] = 2;
        i++;
        count2--;
    }

    printf("sorted array: ");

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

    sortArray(arr, n);

    return 0;
}