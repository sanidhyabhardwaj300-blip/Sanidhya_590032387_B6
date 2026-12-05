#include <stdio.h>

int main() {
    FILE *fp;
    int numbers[10];
    int i, position, value;
    long location;

    printf("Enter 10 integers:\n");

    for (i = 0; i < 10; i++)
        scanf("%d", &numbers[i]);

    fp = fopen("numbers.dat", "wb");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    if (fwrite(numbers, sizeof(int), 10, fp) != 10) {
        printf("Error writing file.\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);

    fp = fopen("numbers.dat", "rb");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    printf("Enter record position (1-10): ");
    scanf("%d", &position);

    if (position < 1 || position > 10) {
        printf("Invalid position.\n");
        fclose(fp);
        return 1;
    }

    rewind(fp);

    if (fseek(fp, (position - 1) * sizeof(int), SEEK_SET) != 0) {
        printf("Seek error.\n");
        fclose(fp);
        return 1;
    }

    location = ftell(fp);

    if (fread(&value, sizeof(int), 1, fp) != 1) {
        printf("Read error.\n");
        fclose(fp);
        return 1;
    }

    printf("Integer at position %d = %d\n", position, value);
    printf("Byte position using ftell() = %ld\n", location);

    fclose(fp);

    return 0;
}