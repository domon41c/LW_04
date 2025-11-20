#include <stdio.h>
#include <string.h>
#include <ctype.h>

int isInteger(const char *str) {
    if (str == NULL || *str == '\0') {
        return 0;
    }

    int i = 0;

    if (str[0] == '-' || str[0] == '+') {
        if (str[1] == '\0') {
            return 0;
        }
        i = 1;
    }

    for (; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[100];

    printf("Enter a string to check: ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (isInteger(input)) {
            printf("YES. The string \"%s\" is an integer.\n", input);
        } else {
            printf("NO. The string \"%s\" is NOT an integer.\n", input);
        }
    }

    return 0;
}