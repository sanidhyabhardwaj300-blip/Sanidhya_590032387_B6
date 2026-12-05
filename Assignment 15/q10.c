#include <stdio.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main() {
    FILE *fp;
    struct Student s;
    int roll, found = 0;

    printf("Enter roll number to search: ");
    scanf("%d", &roll);

    fp = fopen("students.dat", "rb");

    if (fp == NULL) {
        printf("Error opening students.dat\n");
        return 1;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1) {

        if (s.roll == roll) {
            printf("\nRecord Found\n");
            printf("Roll Number: %d\n", s.roll);
            printf("Name: %s\n", s.name);
            printf("Marks: %.2f\n", s.marks);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student record not found.\n");

    fclose(fp);

    return 0;
}