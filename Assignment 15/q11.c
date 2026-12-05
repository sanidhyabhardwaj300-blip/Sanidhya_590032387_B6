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
    float newMarks;

    printf("Enter roll number: ");
    scanf("%d", &roll);

    fp = fopen("students.dat", "rb+");

    if (fp == NULL) {
        printf("Error opening students.dat\n");
        return 1;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1) {

        if (s.roll == roll) {

            printf("Current marks: %.2f\n", s.marks);
            printf("Enter new marks: ");
            scanf("%f", &newMarks);

            s.marks = newMarks;

            if (fseek(fp, -(long)sizeof(s), SEEK_CUR) != 0) {
                printf("Error seeking in file.\n");
                fclose(fp);
                return 1;
            }

            if (fwrite(&s, sizeof(s), 1, fp) != 1) {
                printf("Error updating record.\n");
                fclose(fp);
                return 1;
            }

            found = 1;
            printf("Record updated successfully.\n");
            break;
        }
    }

    if (!found)
        printf("Student not found.\n");

    fclose(fp);

    return 0;
}