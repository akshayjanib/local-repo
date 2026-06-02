#include <stdio.h>

int min(int arr[], int size){
    int i;
    int mini=arr[0];
    for(i=1; i<size; i++){
        if(arr[i]<mini){
            mini=arr[i];

        }
    }
    return mini;
}
int max(int arr[],int size){
    int i;
    int maxi=arr[0];
    for(i=1; i<size; i++){
        if(arr[i]>maxi){
            maxi=arr[i];
        }
    }
    return maxi;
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

    int minimum_element=min(arr,n);
    int maximum_element=max(arr,n);

    printf("mini : %d\n",minimum_element);
    printf("maxi : %d \n",maximum_element);
    return 0;

}
