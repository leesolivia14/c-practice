#include <stdio.h>

int main(int argc, char *argv[]) {
    // argc ("argument count") is the length of array
    // argv ("argument vector") is the array of strings
    printf("argc = %d\n", argc);

    for (int i=0; i<argc; i++) {
        printf("argv[%d] = %s\n", i, argv[i]);
    }
    return 0;
}