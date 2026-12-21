#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX_ATTEMPTS 3
#define STORED_PASSWORD "Campus@123"

int main(void) {
    char password[100];
    int attempts = 0, upper, lower, digit, special, i, valid;
    printf("===== PASSWORD STRENGTH CHECKER =====\n");
    printf("Create/check a password: ");
    if (scanf("%99s", password) != 1) return 1;
    upper = lower = digit = special = 0;
    for (i = 0; password[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)password[i];
        if (isupper(ch)) upper = 1;
        else if (islower(ch)) lower = 1;
        else if (isdigit(ch)) digit = 1;
        else special = 1;
    }
    valid = strlen(password) >= 8 && upper && lower && digit && special;
    printf("\nPassword length: %s\nUppercase: %s\nLowercase: %s\nDigit: %s\nSpecial character: %s\n",
           strlen(password) >= 8 ? "OK" : "Too short", upper ? "Yes" : "No",
           lower ? "Yes" : "No", digit ? "Yes" : "No", special ? "Yes" : "No");
    printf("Strength: %s\n", valid ? "Strong" : "Weak - improve your password");
    puts("\n===== DEMO LOGIN (sample password configured in source) =====");
    while (attempts < MAX_ATTEMPTS) {
        printf("Enter demo login password: ");
        if (scanf("%99s", password) != 1) return 1;
        if (strcmp(password, STORED_PASSWORD) == 0) {
            puts("Login successful."); return 0;
        }
        attempts++;
        printf("Incorrect password. Attempts remaining: %d\n", MAX_ATTEMPTS - attempts);
    }
    puts("Account temporarily locked after 3 failed attempts.");
    return 0;
}
