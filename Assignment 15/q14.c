#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

struct Student {
    int id;
    char name[50];
    int age;
    char gender[20];
    float marks;
    float attendance;
    int missingMarks;
};

int main() {
    FILE *fp, *out, *report;
    struct Student students[MAX];

    char line[300];
    char marksStr[30];

    int count = 0;
    int original = 0;
    int duplicates = 0;
    int invalid = 0;
    int corrected = 0;
    int finalCount = 0;

    float totalMarks = 0;
    int validMarksCount = 0;
    float averageMarks;

    fp = fopen("students.csv", "r");

    if (fp == NULL) {
        printf("Error opening students.csv\n");
        return 1;
    }

    /* Skip header */
    if (fgets(line, sizeof(line), fp) == NULL) {
        printf("CSV file is empty.\n");
        fclose(fp);
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {

        int duplicate = 0;
        int i;

        /* Remove blank lines */
        if (line[0] == '\n' || line[0] == '\r')
            continue;

        original++;

        struct Student s;
        s.missingMarks = 0;

        int fields = sscanf(
            line,
            "%d,%49[^,],%d,%19[^,],%29[^,],%f",
            &s.id,
            s.name,
            &s.age,
            s.gender,
            marksStr,
            &s.attendance
        );

        if (fields < 5) {
            invalid++;
            continue;
        }

        /* Check duplicate ID */
        for (i = 0; i < count; i++) {
            if (students[i].id == s.id) {
                duplicate = 1;
                break;
            }
        }

        if (duplicate) {
            duplicates++;
            continue;
        }

        /* Missing marks */
        if (strlen(marksStr) == 0) {
            s.missingMarks = 1;
            s.marks = 0;
        } else {
            s.marks = atof(marksStr);

            if (s.marks < 0 || s.marks > 100) {
                invalid++;
                continue;
            }

            totalMarks += s.marks;
            validMarksCount++;
        }

        /* Validate attendance */
        if (s.attendance < 0 || s.attendance > 100) {
            invalid++;
            continue;
        }

        students[count++] = s;
    }

    fclose(fp);

    if (validMarksCount > 0)
        averageMarks = totalMarks / validMarksCount;
    else
        averageMarks = 0;

    /* Replace missing marks with average */
    for (int i = 0; i < count; i++) {

        if (students[i].missingMarks) {
            students[i].marks = averageMarks;
            corrected++;
        }
    }

    out = fopen("cleaned_students.csv", "w");

    if (out == NULL) {
        printf("Error creating cleaned_students.csv\n");
        return 1;
    }

    fprintf(out, "ID,Name,Age,Gender,Marks,Attendance\n");

    for (int i = 0; i < count; i++) {

        if (fprintf(out, "%d,%s,%d,%s,%.2f,%.2f\n",
                    students[i].id,
                    students[i].name,
                    students[i].age,
                    students[i].gender,
                    students[i].marks,
                    students[i].attendance) < 0) {
            printf("Error writing cleaned data.\n");
            fclose(out);
            return 1;
        }

        finalCount++;
    }

    fclose(out);

    /* Generate report */
    report = fopen("report.txt", "w");

    if (report == NULL) {
        printf("Error creating report.txt\n");
        return 1;
    }

    fprintf(report, "DATASET CLEANING REPORT\n");
    fprintf(report, "=======================\n");
    fprintf(report, "Original Records: %d\n", original);
    fprintf(report, "Duplicate Records: %d\n", duplicates);
    fprintf(report, "Invalid Records: %d\n", invalid);
    fprintf(report, "Corrected Records: %d\n", corrected);
    fprintf(report, "Final Records: %d\n", finalCount);
    fprintf(report, "Average Marks Used: %.2f\n", averageMarks);

    fclose(report);

    printf("\nDataset preprocessing completed.\n");
    printf("Original Records = %d\n", original);
    printf("Duplicate Records = %d\n", duplicates);
    printf("Invalid Records = %d\n", invalid);
    printf("Corrected Records = %d\n", corrected);
    printf("Final Records = %d\n", finalCount);
    printf("\nCleaned data saved in cleaned_students.csv\n");
    printf("Report saved in report.txt\n");

    return 0;
}