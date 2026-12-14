#include <stdio.h>
#include <string.h>

void reverse(char *s) {
    char tmp;
    for (size_t i=0; i<strlen(s); i++) {
        tmp = s[i];
        s[i] = s[strlen(s) - i];
        s[strlen(s) - i] = tmp;
        if (strlen(s) - i == i) {
            break;
        }
    }

    printf("%s\n", s);

}

int main() {
    char word[] = "hello";
    reverse(word);
}