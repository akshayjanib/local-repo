#include <stdio.h>
#include <string.h>

void rearrangeString(char str[], int d)
{
    int freq[256] = {0};
    int i, j;
    int length = strlen(str);
    char result[100];

    for(i = 0; i < length; i++)
    {
        freq[str[i]]++;
    }

    for(i = 0; i < length; i++)
    {
        result[i] = '\0';
    }

    for(i = 0; i < length; i++)
    {
        int max = 0;
        char ch;

        for(j = 0; j < 256; j++)
        {
            if(freq[j] > max)
            {
                max = freq[j];
                ch = j;
            }
        }

        int pos;

        for(pos = 0; pos < length; pos++)
        {
            if(result[pos] == '\0')
            {
                int valid = 1;

                for(j = 1; j < d; j++)
                {
                    if((pos - j >= 0 && result[pos - j] == ch) ||
                       (pos + j < length && result[pos + j] == ch))
                    {
                        valid = 0;
                        break;
                    }
                }

                if(valid)
                {
                    result[pos] = ch;
                    freq[ch]--;
                    break;
                }
            }
        }
    }

    printf("output: ");

    for(i = 0; i < length; i++)
    {
        printf("%c", result[i]);
    }
}

int main()
{
    char str[100];
    int d;

    printf("enter the string: ");
    scanf("%s", str);

    printf("enter distance: ");
    scanf("%d", &d);

    rearrangeString(str, d);

    return 0;
}