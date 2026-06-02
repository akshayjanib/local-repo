#include <stdio.h>

void reverseArray(int arr[], int size)
{
    int temp;
    int j=size-1;
    for(int i=0; i<size/2;i++){
        temp=arr[i];
        arr[i]=arr[j];
        arr[j]=temp;
        j--;
    }
    printf("reversed array: ");
    
    for(int i = 0; i < size; i++)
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

    reverseArray(arr, n);

    return 0;
}