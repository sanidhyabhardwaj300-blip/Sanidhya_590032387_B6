#include <stdio.h>
#include <stdlib.h>

void createArray(int **arr, int n)
{
    int i;

    *arr = (int *)malloc(n * sizeof(int));

    if (*arr == NULL)
    {
        return;
    }

    printf("Enter %d elements:\n", n);

    for (i = 0; i < n; i++)
    {
        scanf("%d", &(*arr)[i]);
    }
}

int main()
{
    int *arr = NULL;
    int n, i;

    printf("Enter size of array: ");
    scanf("%d", &n);

    createArray(&arr, n);

    if (arr == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Array elements are:\n");

    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    free(arr);
    arr = NULL;

    return 0;
}