#include <stdio.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main() {
    FILE *fp;
    struct Student s;
    int i;

    fp = fopen("students.dat", "wb");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    for (i = 0; i < 5; i++) {

        printf("\nStudent %d\n", i + 1);

        printf("Enter roll number: ");
        scanf("%d", &s.roll);

        printf("Enter name: ");
        scanf(" %49[^\n]", s.name);

        printf("Enter marks: ");
        scanf("%f", &s.marks);

        if (fwrite(&s, sizeof(s), 1, fp) != 1) {
            printf("Error writing record.\n");
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    fp = fopen("students.dat", "rb");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    printf("\n--- Student Records ---\n");

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        printf("\nRoll: %d\n", s.roll);
        printf("Name: %s\n", s.name);
        printf("Marks: %.2f\n", s.marks);
    }

    fclose(fp);

    return 0;
}