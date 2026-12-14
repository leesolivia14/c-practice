#include <stdio.h>
#include <string.h>

// waits for you to type a line, stores it in a buffer (char array),
// then reports how long it is.
int main() {
    char line[100] = ""; // Automatically puts '\0' at index 0 (and zeros the rest)

    printf("Enter text: ");

    // a string is a char of an array in c 😳
    char *input = fgets(line, sizeof(line), stdin);

    // char *input declares a POINTER to the first character's address so you can store multiple characters
    // char input only holds a single character.
    // fgets() expects a pointer.
    if (input) {
        line[strcspn(line, "\n")] = '\0'; // to strip the enter key! enter is considered an input, so even typing nothing and hitting enter would return length 1. strcspn finds the index of the enter key and replaces it with null
        printf("Length: %zu\n", strlen(line)); // signed integer because strlen returns size_t. int is signed.
    } else {
        printf("No input.\n");
    }

    return 0;
}