#include <stdio.h>

void findFrequency(int arr[], int n)
{
    int i, j, count;
    int visited[100] = {0};

    for(i = 0; i < n; i++)
    {
        if(visited[i] == 1)
        {
            continue;
        }

        count = 1;

        for(j = i + 1; j < n; j++)
        {
            if(arr[i] == arr[j])
            {
                count++;
                visited[j] = 1;
            }
        }

        printf("%d: %d\n", arr[i], count);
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

    findFrequency(arr, n);

    return 0;
}