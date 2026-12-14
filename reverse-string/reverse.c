#include <stdio.h>
#include <string.h>

void reverse(char *s) {
    char tmp;
    size_t len = strlen(s);
    for (size_t i=0; i<len-1; i++) {
        tmp = s[i];
        s[i] = s[len - i - 1];
        s[len - i - 1] = tmp;
        if (len - i - 1 == i) {
            break;
        }
    }

    printf("%s\n", s);

}

int main() {
    char word[] = "hello";
    reverse(word);
}