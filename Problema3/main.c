#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void panic(const char* message) {
    fprintf(stderr, "# Panic: %s\n", message);
    abort();  // Terminates the program abnormally
}

void warn(const char* message) {
    fprintf(stderr, "# Warn: %s\n", message);
}

// --- Recognition Functions ---

/**
 * @brief Validates if a string is in scientific notation.
 * e.g., "1.23e45", "-6.022E+23", "5e-10"
 */
bool is_scientific_notation(const char* str) {
    if (str == NULL || *str == '\0') {
        return false;
    }

    char* endptr;
    strtod(str, &endptr);

    // The entire string must be a valid float.
    if (*endptr != '\0') {
        return false;
    }

    // It must contain 'e' or 'E' to be considered scientific notation.
    if (strchr(str, 'e') != NULL || strchr(str, 'E') != NULL) {
        return true;
    }

    return false;
}

/**
 * @brief Validates if a string is a valid IPv4 address.
 * e.g., "192.168.1.1", "0.0.0.0"
 */
bool is_ip_address(const char* str) {
    if (str == NULL) {
        return false;
    }
    int a, b, c, d;
    char extra;
    // Use sscanf to parse the numbers and check for extra characters.
    int result = sscanf(str, "%d.%d.%d.%d%c", &a, &b, &c, &d, &extra);

    if (result != 4) {
        return false;
    }

    // Check if each part is in the valid range [0, 255].
    if (a >= 0 && a <= 255 && b >= 0 && b <= 255 && c >= 0 && c <= 255 &&
        d >= 0 && d <= 255) {
        return true;
    }

    return false;
}

/**
 * @brief Validates if a string is a plausible email address.
 * This is a simplified check and may not cover all edge cases.
 * e.g., "test@example.com", "user.name+tag@gmail.co.uk"
 */
bool is_email_address(const char* str) {
    if (str == NULL)
        return false;

    const char* at = strchr(str, '@');
    if (at == NULL || at == str || *(at + 1) == '\0') {
        return false;  // No '@', or starts/ends with '@'
    }

    if (strrchr(str, '@') != at) {
        return false;  // More than one '@'
    }

    // Local part validation
    int local_len = at - str;
    if (str[0] == '.' || str[local_len - 1] == '.') {
        return false;  // Starts or ends with a dot
    }
    for (int i = 0; i < local_len; i++) {
        if (!isalnum(str[i]) && str[i] != '.' && str[i] != '_' &&
            str[i] != '+' && str[i] != '-') {
            return false;
        }
        if (str[i] == '.' && i + 1 < local_len && str[i + 1] == '.') {
            return false;  // Double dot
        }
    }

    // Domain part validation
    const char* domain_part = at + 1;
    const char* last_dot = strrchr(domain_part, '.');
    if (last_dot == NULL || last_dot == domain_part ||
        *(last_dot + 1) == '\0') {
        return false;  // No dot, or starts/ends with a dot
    }

    if (domain_part[0] == '-' || domain_part[strlen(domain_part) - 1] == '-') {
        return false;  // Starts or ends with a hyphen
    }

    for (const char* p = domain_part; *p != '\0'; ++p) {
        if (!isalnum(*p) && *p != '.' && *p != '-') {
            return false;
        }
        if (*p == '.' && *(p + 1) == '.') {
            return false;  // Double dots
        }
    }

    // TLD validation
    for (const char* p = last_dot + 1; *p != '\0'; ++p) {
        if (!isalpha(*p)) {
            return false;  // TLD must be letters
        }
    }
    if (strlen(last_dot + 1) < 2) {
        return false;  // TLD must be at least 2 chars long
    }

    return true;
}

// --- Test Cases ---

typedef struct {
    const char* input;
    bool is_sci;
    bool is_ip;
    bool is_email;
} TestCase;

TestCase tests[] = {
    // Scientific Notation
    {"1.23e45", true, false, false},
    {"-6.022E23", true, false, false},
    {"5e-10", true, false, false},

    // IP Addresses
    {"192.168.1.1", false, true, false},
    {"0.0.0.0", false, true, false},
    {"255.255.255.255", false, true, false},
    {"192.168.1.1.1", false, false, false},
    {"192.168.1.1a", false, false, false},
    {"-1.2.3.4", false, false, false},

    // Email Addresses
    {"test@example.com", false, false, true},
    {"user.name+tag@gmail.co.uk", false, false, true},
    {"user_name@domain.org", false, false, true},
    {"123@domain.net", false, false, true},
    {"test@localhost", false, false, false},
    {"a@b.c", false, false, false},

    // Mixed/Invalid
    {"hello world", false, false, false},
    {"", false, false, false},
};

int main(void) {
    int num_tests = sizeof(tests) / sizeof(TestCase);
    int passed_tests = 0;

    for (int i = 0; i < num_tests; i++) {
        TestCase t = tests[i];
        bool sci_result = is_scientific_notation(t.input);
        bool ip_result = is_ip_address(t.input);
        bool email_result = is_email_address(t.input);

        bool passed = (sci_result == t.is_sci) && (ip_result == t.is_ip) &&
                      (email_result == t.is_email);

        if (passed) {
            passed_tests++;
            printf("[PASS] Input: \"%s\"\n", t.input);
        } else {
            printf("[FAIL] Input: \"%s\"\n", t.input);
            if (sci_result != t.is_sci) {
                printf("       Scientific: expected %s, got %s\n",
                       t.is_sci ? "true" : "false",
                       sci_result ? "true" : "false");
            }
            if (ip_result != t.is_ip) {
                printf("       IP Address: expected %s, got %s\n",
                       t.is_ip ? "true" : "false",
                       ip_result ? "true" : "false");
            }
            if (email_result != t.is_email) {
                printf("       Email: expected %s, got %s\n",
                       t.is_email ? "true" : "false",
                       email_result ? "true" : "false");
            }
        }
    }

    printf("\n%d/%d tests passed.\n", passed_tests, num_tests);

    return (passed_tests == num_tests) ? 0 : 1;
}
