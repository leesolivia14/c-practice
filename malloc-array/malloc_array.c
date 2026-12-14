#include <stdio.h>
#include <stdlib.h>

int main() {
    size_t n = 10;
    int *arr = malloc(n * sizeof(int));
    if (arr == NULL) {
        printf("arr is null. quitting program.");
        return 0;
    }

    for (size_t i=0; i<n; i++) {
        arr[i] = i*i;
        printf("%d ", arr[i]);
    }
    free(arr);
    return 0;
}