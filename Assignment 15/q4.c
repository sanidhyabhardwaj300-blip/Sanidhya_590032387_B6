#include <stdio.h>

int main()
{
    FILE *fp;
    int roll;
    char name[50];
    float marks;
    int ch;

    fp = fopen("students.txt", "a");

    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    printf("Enter roll number: ");
    scanf("%d", &roll);

    printf("Enter name: ");
    scanf(" %[^\n]", name);

    printf("Enter marks: ");
    scanf("%f", &marks);

    if (fprintf(fp, "%d,%s,%.2f\n", roll, name, marks) < 0)
    {
        printf("Error writing record.\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);

    fp = fopen("students.txt", "r");

    if (fp == NULL)
    {
        printf("Error opening file for reading.\n");
        return 1;
    }

    printf("\nComplete contents of students.txt:\n");

    while ((ch = fgetc(fp)) != EOF)
        putchar(ch);

    fclose(fp);

    return 0;
}