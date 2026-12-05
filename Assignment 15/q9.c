#include <stdio.h>

struct Employee {
    int id;
    char name[50];
    char department[50];
    float salary;
};

int main() {
    FILE *fp;
    struct Employee e;
    int n, i;

    fp = fopen("employees.dat", "ab");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    printf("How many employees to add? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {

        printf("\nEmployee %d\n", i + 1);

        printf("ID: ");
        scanf("%d", &e.id);

        printf("Name: ");
        scanf(" %49[^\n]", e.name);

        printf("Department: ");
        scanf(" %49[^\n]", e.department);

        printf("Salary: ");
        scanf("%f", &e.salary);

        if (fwrite(&e, sizeof(e), 1, fp) != 1) {
            printf("Error writing record.\n");
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    fp = fopen("employees.dat", "rb");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    printf("\n--- Employee Records ---\n");

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        printf("\nID: %d\n", e.id);
        printf("Name: %s\n", e.name);
        printf("Department: %s\n", e.department);
        printf("Salary: %.2f\n", e.salary);
    }

    fclose(fp);

    return 0;
}