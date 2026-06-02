#include <stdio.h>

int sum(int arr[],int size){
    int sum=0;
    for(int i=0; i<size; i++){
        sum+=arr[i];

    }
    return sum;
}

int main(){
    int arr[100];
    int n, i;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("Array elements are: ");

    for(i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int sumtotal=sum(arr,n);

    printf("total sum : %d",sumtotal);
}