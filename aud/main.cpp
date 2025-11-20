#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LEN 1000

void reverse_str(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

int is_smaller(char *str1, char *str2) {
    int n1 = strlen(str1), n2 = strlen(str2);
    if (n1 < n2) return 1;
    if (n1 > n2) return 0;
    return strcmp(str1, str2) < 0;
}

void big_add(char *str1, char *str2, char *result) {
    char s1[MAX_LEN], s2[MAX_LEN];
    strcpy(s1, str1);
    strcpy(s2, str2);
    reverse_str(s1);
    reverse_str(s2);

    int len1 = strlen(s1);
    int len2 = strlen(s2);
    int max_len = (len1 > len2) ? len1 : len2;
    int carry = 0;
    int k = 0;

    for (int i = 0; i < max_len; i++) {
        int num1 = (i < len1) ? (s1[i] - '0') : 0;
        int num2 = (i < len2) ? (s2[i] - '0') : 0;
        int sum = num1 + num2 + carry;
        result[k++] = (sum % 10) + '0';
        carry = sum / 10;
    }

    if (carry) {
        result[k++] = carry + '0';
    }
    result[k] = '\0';
    reverse_str(result);
}

void big_sub(char *str1, char *str2, char *result) {
    char s1[MAX_LEN], s2[MAX_LEN];
    int negative = 0;

    if (is_smaller(str1, str2)) {
        strcpy(s1, str2);
        strcpy(s2, str1);
        negative = 1;
    } else {
        strcpy(s1, str1);
        strcpy(s2, str2);
    }

    reverse_str(s1);
    reverse_str(s2);

    int len1 = strlen(s1);
    int len2 = strlen(s2);
    int carry = 0;
    int k = 0;

    for (int i = 0; i < len1; i++) {
        int num1 = (s1[i] - '0');
        int num2 = (i < len2) ? (s2[i] - '0') : 0;
        int sub = num1 - num2 - carry;

        if (sub < 0) {
            sub = sub + 10;
            carry = 1;
        } else {
            carry = 0;
        }
        result[k++] = sub + '0';
    }

    while (k > 1 && result[k - 1] == '0') {
        k--;
    }
    if (negative) {
        result[k++] = '-';
    }
    result[k] = '\0';
    reverse_str(result);
}

void big_mult(char *str1, char *str2, char *result) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    if (len1 == 0 || len2 == 0) {
        strcpy(result, "0");
        return;
    }

    int *vals = (int *)calloc(len1 + len2, sizeof(int));
    
    for (int i = len1 - 1; i >= 0; i--) {
        for (int j = len2 - 1; j >= 0; j--) {
            int mul = (str1[i] - '0') * (str2[j] - '0');
            int sum = mul + vals[i + j + 1];
            vals[i + j + 1] = sum % 10;
            vals[i + j] += sum / 10;
        }
    }

    int k = 0;
    while (k < len1 + len2 && vals[k] == 0) {
        k++;
    }

    if (k == len1 + len2) {
        strcpy(result, "0");
    } else {
        int pos = 0;
        while (k < len1 + len2) {
            result[pos++] = vals[k++] + '0';
        }
        result[pos] = '\0';
    }
    free(vals);
}

void factorial(int n) {
    int res[MAX_LEN];
    res[0] = 1;
    int res_size = 1;

    for (int x = 2; x <= n; x++) {
        int carry = 0;
        for (int i = 0; i < res_size; i++) {
            int prod = res[i] * x + carry;
            res[i] = prod % 10;
            carry = prod / 10;
        }
        while (carry) {
            res[res_size] = carry % 10;
            carry = carry / 10;
            res_size++;
        }
    }

    printf("Factorial of %d is: ", n);
    for (int i = res_size - 1; i >= 0; i--) {
        printf("%d", res[i]);
    }
    printf("\n");
}

int main() {
    int choice;
    char buffer[MAX_LEN];
    char num1[MAX_LEN], num2[MAX_LEN], res[MAX_LEN * 2];

    do {
        printf("\n--- String Processing Menu ---\n");
        printf("1. Character frequency in a word\n");
        printf("2. Check if string is a word\n");
        printf("3. Big Integer Arithmetic (+, -, *)\n");
        printf("4. Factorial of N (<= 200)\n");
        printf("0. Exit\n");
        printf("Your choice: ");
        if (scanf("%d", &choice) != 1) break;
        while (getchar() != '\n');

        switch (choice) {
            case 1: {
                printf("Enter a word: ");
                scanf("%s", buffer);
                int freq[256] = {0};
                for (int i = 0; buffer[i] != '\0'; i++) {
                    freq[(unsigned char)buffer[i]]++;
                }
                printf("Character frequencies:\n");
                for (int i = 0; i < 256; i++) {
                    if (freq[i] > 0) {
                        printf("'%c': %d\n", i, freq[i]);
                    }
                }
                break;
            }
            case 2: {
                printf("Enter a string: ");
                scanf("%s", buffer);
                int is_word = 1;
                for (int i = 0; buffer[i] != '\0'; i++) {
                    if (!isalpha(buffer[i])) {
                        is_word = 0;
                        break;
                    }
                }
                if (is_word) printf("This is a valid word.\n");
                else printf("This is NOT a valid word (contains non-letters).\n");
                break;
            }
            case 3: {
                printf("Enter first big number: ");
                scanf("%s", num1);
                printf("Enter second big number: ");
                scanf("%s", num2);
                
                big_add(num1, num2, res);
                printf("Sum: %s\n", res);

                big_sub(num1, num2, res);
                printf("Difference: %s\n", res);

                big_mult(num1, num2, res);
                printf("Product: %s\n", res);
                break;
            }
            case 4: {
                int n;
                printf("Enter N (<= 200): ");
                scanf("%d", &n);
                if (n < 0 || n > 200) {
                    printf("Invalid input. N must be between 0 and 200.\n");
                } else {
                    factorial(n);
                }
                break;
            }
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option.\n");
        }
    } while (choice != 0);

    return 0;
}