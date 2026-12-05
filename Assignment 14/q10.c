#include <stdio.h>
#include <stdlib.h>

int main()
{
    int *arr;
    int *temp;
    int n, newSize, i;

    printf("Enter initial size: ");
    scanf("%d", &n);

    arr = (int *)malloc(n * sizeof(int));

    if (arr == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter %d elements:\n", n);

    for (i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("Enter new size: ");
    scanf("%d", &newSize);

    temp = (int *)realloc(arr, newSize * sizeof(int));

    if (temp == NULL)
    {
        printf("Memory reallocation failed.\n");
        free(arr);
        arr = NULL;
        return 1;
    }

    arr = temp;

    if (newSize > n)
    {
        printf("Enter %d additional elements:\n", newSize - n);

        for (i = n; i < newSize; i++)
        {
            scanf("%d", &arr[i]);
        }
    }

    printf("Complete array:\n");

    for (i = 0; i < newSize; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    free(arr);
    arr = NULL;

    return 0;
}