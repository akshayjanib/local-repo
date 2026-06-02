#include <stdio.h>

void findMissingTwoNumbers(int arr[], int n)
{
    int i, j;
    int found;

    printf("missing numbers: ");

    for(i = 1; i <= n + 2; i++)
    {
        found = 0;

        for(j = 0; j < n; j++)
        {
            if(arr[j] == i)
            {
                found = 1;
                break;
            }
        }

        if(found == 0)
        {
            printf("%d ", i);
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

    findMissingTwoNumbers(arr, n);

    return 0;
}