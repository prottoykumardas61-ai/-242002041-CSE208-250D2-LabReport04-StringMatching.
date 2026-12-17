
#include <stdio.h>
#include <string.h>

#define MAX_LEN 10005

void buildLPS(char pat[], int m, int lps[])
{
    int len = 0;
    int i = 1;

    lps[0] = 0;

    while (i < m)
    {
        if (pat[i] == pat[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else if (len != 0)
        {
            len = lps[len - 1];
        }
        else
        {
            lps[i] = 0;
            i++;
        }
    }
}

void kmpLinear(char text[], char pat[])
{
    int n = strlen(text);
    int m = strlen(pat);

    int lps[MAX_LEN];
    int i = 0, j = 0;
    int found = 0;

    buildLPS(pat, m, lps);

    printf("Linear Matching: ");

    while (i < n)
    {
        if (text[i] == pat[j])
        {
            i++;
            j++;
        }

        if (j == m)
        {
            printf("%s%d", found ? " " : "", i - j);
            found = 1;
            j = lps[j - 1];
        }
        else if (i < n && text[i] != pat[j])
        {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    if (!found)
        printf("Not Found");

    printf("\n");
}

void kmpCircular(char text[], char pat[])
{
    int n = strlen(text);
    int m = strlen(pat);

    int lps[MAX_LEN];
    int i = 0, j = 0;
    int found = 0;

    int virtualLength = n + m - 1;

    buildLPS(pat, m, lps);

    printf("Circular Matching: ");

    while (i < virtualLength)
    {
        char current = text[i % n];

        if (current == pat[j])
        {
            i++;
            j++;
        }

        if (j == m)
        {
            int start = i - j;

            if (start < n)
            {
                printf("%s%d", found ? " " : "", start);
                found = 1;
            }

            j = lps[j - 1];
        }
        else if (i < virtualLength && current != pat[j])
        {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    if (!found)
        printf("Not Found");

    printf("\n");
}

int main()
{
    char text[MAX_LEN];
    char pattern[MAX_LEN];

    printf("Enter DNA Sequence: ");
    scanf("%10004s", text);

    printf("Enter Pattern: ");
    scanf("%10004s", pattern);

    int n = strlen(text);
    int m = strlen(pattern);

    if (n == 0 || m == 0 || m > n)
    {
        printf("Invalid Input!\n");
        return 1;
    }

    kmpLinear(text, pattern);
    kmpCircular(text, pattern);

    return 0;
}
