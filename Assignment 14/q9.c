#include <stdio.h>
#include <stdlib.h>

int main()
{
    int *oldArray;
    int *newArray;
    int i;

    oldArray = (int *)calloc(3, sizeof(int));

    if (oldArray == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter 3 integers:\n");

    for (i = 0; i < 3; i++)
    {
        scanf("%d", &oldArray[i]);
    }

    newArray = (int *)calloc(5, sizeof(int));

    if (newArray == NULL)
    {
        printf("Memory allocation failed.\n");
        free(oldArray);
        oldArray = NULL;
        return 1;
    }

    for (i = 0; i < 3; i++)
    {
        newArray[i] = oldArray[i];
    }

    printf("Enter 2 additional integers:\n");

    for (i = 3; i < 5; i++)
    {
        scanf("%d", &newArray[i]);
    }

    printf("Expanded array:\n");

    for (i = 0; i < 5; i++)
    {
        printf("%d ", newArray[i]);
    }

    printf("\n");

    free(oldArray);
    oldArray = NULL;

    free(newArray);
    newArray = NULL;

    return 0;
}