#include<stdio.h>
#include<string.h>

void divide_string(char *str, int n)
{
    int len = strlen(str);

    if(len % n != 0)
    {
        printf("String cannot be divided into %d equal parts\n", n);
        return;
    }

    int part_size = len / n;

    for(int i = 0; i < len; i++)
    {
        printf("%c", str[i]);

        if((i + 1) % part_size == 0)
        {
            printf("\n");
        }
    }
}

int main()
{
    char str[100];
    int n;

    printf("Enter the string: ");
    scanf("%s", str);

    printf("Enter number of parts: ");
    scanf("%d", &n);

    divide_string(str, n);

    return 0;
}