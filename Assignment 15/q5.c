#include <stdio.h>
#include <string.h>

int main()
{
    FILE *fp;
    char line[500];
    char longest[500] = "";
    int lineNumber = 0;
    int maxLength = 0;

    fp = fopen("story.txt", "r");

    if (fp == NULL)
    {
        printf("Cannot open story.txt\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        lineNumber++;

        printf("%d: %s", lineNumber, line);

        int length = strlen(line);

        if (length > maxLength)
        {
            maxLength = length;
            strcpy(longest, line);
        }
    }

    fclose(fp);

    printf("\nLongest line:\n%s", longest);
    printf("\nLength = %d characters\n", maxLength);

    return 0;
}