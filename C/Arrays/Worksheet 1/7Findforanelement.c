#include <stdio.h>

void searchElement(int arr[], int n, int key)
{
    int i, found = 0;

    for(i = 0; i < n; i++)
    {
        if(arr[i] == key)
        {
            printf("element found at index: %d", i);
            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("element not found");
    }
}

int main()
{
    int arr[100];
    int n, i, key;

    printf("enter the number of elements: ");
    scanf("%d", &n);

    printf("enter the elements: ");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("enter the element to find: ");
    scanf("%d", &key);

    searchElement(arr, n, key);

    return 0;
}