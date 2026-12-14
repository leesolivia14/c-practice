#include <stdio.h>
#include <string.h>

void reverse(char *s) {
    char tmp;
    size_t len = strlen(s);
    if (len == 0) {
        return;
    }
    for (size_t i=0; i<len-1; i++) {
        if ((len - i - 1 <= i)) {
            break; // instead of doing this if statement, we could just end the loop at i < len / 2!
        }
        tmp = s[i];
        s[i] = s[len - i - 1];
        s[len - i - 1] = tmp;
    }

    printf("%s\n", s);

}

int main() {
    char word[] = "hell";
    reverse(word);
}

// try making a left and right pointer solution too