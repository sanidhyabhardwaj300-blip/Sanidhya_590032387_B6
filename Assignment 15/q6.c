#include <stdio.h>
#include <string.h>

int main() {
    FILE *in, *out;
    char line[1000];
    char search[100], replace[100];
    char *pos;

    printf("Enter word to search: ");
    scanf("%99s", search);

    printf("Enter replacement word: ");
    scanf("%99s", replace);

    in = fopen("input.txt", "r");

    if (in == NULL) {
        printf("Cannot open input.txt\n");
        return 1;
    }

    out = fopen("output.txt", "w");

    if (out == NULL) {
        printf("Cannot open output.txt\n");
        fclose(in);
        return 1;
    }

    while (fgets(line, sizeof(line), in) != NULL) {

        char *start = line;

        while ((pos = strstr(start, search)) != NULL) {

            while (start < pos) {
                if (fputc(*start, out) == EOF) {
                    printf("Write error.\n");
                    fclose(in);
                    fclose(out);
                    return 1;
                }
                start++;
            }

            if (fprintf(out, "%s", replace) < 0) {
                printf("Write error.\n");
                fclose(in);
                fclose(out);
                return 1;
            }

            start = pos + strlen(search);
        }

        if (fprintf(out, "%s", start) < 0) {
            printf("Write error.\n");
            fclose(in);
            fclose(out);
            return 1;
        }
    }

    fclose(in);
    fclose(out);

    printf("Replacement completed successfully.\n");

    return 0;
}