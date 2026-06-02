#include <stdio.h>

void sortArray(int arr[], int n)
{
    int i, j, temp;

    for(i = 0; i < n - 1; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(arr[i] > arr[j])
            {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void longestConsecutiveSequence(int arr[], int n)
{
    int i;
    int currentLength = 1;
    int maxLength = 1;

    sortArray(arr, n);

    for(i = 1; i < n; i++)
    {
        if(arr[i] == arr[i - 1] + 1)
        {
            currentLength++;
        }
        else if(arr[i] != arr[i - 1])
        {
            currentLength = 1;
        }

        if(currentLength > maxLength)
        {
            maxLength = currentLength;
        }
    }

    printf("longest consecutive sequence length: %d", maxLength);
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

    longestConsecutiveSequence(arr, n);

    return 0;
}