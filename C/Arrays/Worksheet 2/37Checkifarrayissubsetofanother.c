#include <stdio.h>

void checkSubset(int arr1[], int arr2[], int n1, int n2)
{
    int i, j;
    int found;
    int isSubset = 1;

    for(i = 0; i < n2; i++)
    {
        found = 0;

        for(j = 0; j < n1; j++)
        {
            if(arr2[i] == arr1[j])
            {
                found = 1;
                break;
            }
        }

        if(found == 0)
        {
            isSubset = 0;
            break;
        }
    }

    if(isSubset == 1)
    {
        printf("array2 is a subset of array1");
    }
    else
    {
        printf("array2 is not a subset of array1");
    }
}

int main()
{
    int arr1[100], arr2[100];
    int n1, n2, i;

    printf("enter the number of elements in array1: ");
    scanf("%d", &n1);

    printf("enter the elements of array1: ");

    for(i = 0; i < n1; i++)
    {
        scanf("%d", &arr1[i]);
    }

    printf("enter the number of elements in array2: ");
    scanf("%d", &n2);

    printf("enter the elements of array2: ");

    for(i = 0; i < n2; i++)
    {
        scanf("%d", &arr2[i]);
    }

    checkSubset(arr1, arr2, n1, n2);

    return 0;
}