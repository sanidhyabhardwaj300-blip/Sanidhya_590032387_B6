#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
};

int main()
{
    struct Student *s;

    s = (struct Student *)malloc(sizeof(struct Student));

    if (s == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter roll number: ");
    scanf("%d", &s->roll);

    printf("Enter name: ");
    scanf(" %49[^\n]", s->name);

    printf("Enter marks: ");
    scanf("%f", &s->marks);

    printf("\nStudent Details\n");
    printf("Roll Number: %d\n", s->roll);
    printf("Name: %s\n", s->name);
    printf("Marks: %.2f\n", s->marks);

    free(s);
    s = NULL;

    return 0;
}