#include <stdio.h>

void findMajorityElement(int arr[], int n)
{
    int i, j, count;
    int found = 0;

    for(i = 0; i < n; i++)
    {
        count = 1;

        for(j = i + 1; j < n; j++)
        {
            if(arr[i] == arr[j])
            {
                count++;
            }
        }

        if(count > n / 2)
        {
            printf("majority element: %d", arr[i]);
            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("no majority element");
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

    findMajorityElement(arr, n);

    return 0;
}