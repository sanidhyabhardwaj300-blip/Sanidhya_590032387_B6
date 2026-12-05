#include <stdio.h>
#include <string.h>

int main() {
    FILE *fp;
    char line[500], longest[500] = "";
    int lineNo = 1;

    fp = fopen("story.txt", "r");

    if (fp == NULL) {
        printf("Error opening story.txt\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {

        printf("%d: %s", lineNo, line);

        if (strlen(line) > strlen(longest))
            strcpy(longest, line);

        lineNo++;
    }

    fclose(fp);

    printf("\nLongest line:\n%s", longest);

    return 0;
}