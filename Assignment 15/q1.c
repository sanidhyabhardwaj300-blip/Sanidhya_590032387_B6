#include <stdio.h>

int main()
{
    FILE *fp;
    char name[50], course[50];
    int roll;
    float m1, m2, m3;

    fp = fopen("notes.txt", "w");

    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    printf("Enter student name: ");
    scanf(" %[^\n]", name);

    printf("Enter roll number: ");
    scanf("%d", &roll);

    printf("Enter course name: ");
    scanf(" %[^\n]", course);

    printf("Enter marks in three subjects: ");
    scanf("%f %f %f", &m1, &m2, &m3);

    if (fprintf(fp, "Name: %s\nRoll Number: %d\nCourse: %s\nMarks: %.2f %.2f %.2f\n",
                name, roll, course, m1, m2, m3) < 0)
    {
        printf("Error writing to file.\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);

    printf("Data written successfully to notes.txt\n");

    return 0;
}