#include <stdio.h>

void intersectionoftwoarrays(int arr1[], int arr2[], int size1, int size2)
{
    int i = 0;
    int j = 0;
    int arr3[200];
    int k = 0;

    while(i < size1 && j < size2)
    {
        if(arr1[i] < arr2[j])
        {
        
            i++;
        }
        else if(arr1[i] > arr2[j])
        {

            j++;
        }
        else
        {
            arr3[k] = arr1[i];
            i++;
            j++;
            k++;
        }
    }

    printf("the intersection of two arrays: ");

    for(int l = 0; l < k; l++)
    {
        printf("%d ", arr3[l]);
    }
}

int main()
{
    int arr1[100];
    int arr2[100];
    int n1, n2;

    printf("enter the no of elements of arr1: ");
    scanf("%d", &n1);

    printf("enter the elements of arr1: ");

    for(int i = 0; i < n1; i++)
    {
        scanf("%d", &arr1[i]);
    }

    printf("enter the no of elements of arr2: ");
    scanf("%d", &n2);

    printf("enter the elements of arr2: ");

    for(int i = 0; i < n2; i++)
    {
        scanf("%d", &arr2[i]);
        
    }

    intersectionoftwoarrays(arr1, arr2, n1, n2);

    return 0;
}