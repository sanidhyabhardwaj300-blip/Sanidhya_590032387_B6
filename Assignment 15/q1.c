#include <stdio.h>

int main() {
    FILE *fp;
    char name[50], course[50];
    int roll;
    float m1, m2, m3;

    printf("Enter student name: ");
    fgets(name, sizeof(name), stdin);

    printf("Enter roll number: ");
    scanf("%d", &roll);
    getchar();

    printf("Enter course name: ");
    fgets(course, sizeof(course), stdin);

    printf("Enter marks in three subjects: ");
    scanf("%f %f %f", &m1, &m2, &m3);

    fp = fopen("notes.txt", "w");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    fprintf(fp, "Name: %s", name);
    fprintf(fp, "Roll Number: %d\n", roll);
    fprintf(fp, "Course: %s", course);
    fprintf(fp, "Marks: %.2f %.2f %.2f\n", m1, m2, m3);

    fclose(fp);

    printf("Data written successfully to notes.txt\n");

    return 0;
}