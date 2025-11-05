// #include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
// #include <string.h>
#include <time.h>

void panic(const char* message) {
    fprintf(stderr, "# Panic: %s\n", message);
    abort();  // Terminates the program abnormally
}

void warn(const char* message) {
    fprintf(stderr, "# Warn: %s\n", message);
}

// --- Dynamic Memory Management ---

// typedef struct CoeffResult {
// } CoeffResult;

/**
 * @brief Generates the coefficients of (x+1)^n using Pascal's Triangle.
 * Uses dynamic memory (malloc/realloc) to handle the growing size of the
 * coefficient array.
 * @param n The non-negative integer exponent.
 * @param count Pointer to store the number of coefficients (n + 1).
 * @return double* A dynamically allocated array of coefficients. Must be
 * freed.
 * NOTE: For large n, coefficients may lose precision.
 */
double* generate_coefficients(int n, int* count) {
    if (n < 0) {
        *count = 0;
        return NULL;
    }

    *count = n + 1;

    // Handle n=0 case explicitly
    if (n == 0) {
        double* coeffs = (double*)malloc(sizeof(double));
        if (coeffs == NULL) {
            perror("Memory allocation failed");
            exit(EXIT_FAILURE);
        }
        coeffs[0] = 1.0;
        return coeffs;
    }

    // Initialize with n=1 row: {1, 1}
    double* prev_row = (double*)malloc(2 * sizeof(double));
    if (prev_row == NULL) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    prev_row[0] = 1.0;
    prev_row[1] = 1.0;
    int prev_size = 2;

    for (int i = 2; i <= n; ++i) {
        int current_size = i + 1;

        // Dynamically allocate memory for the current row
        double* current_row = (double*)malloc(current_size * sizeof(double));
        if (current_row == NULL) {
            perror("Memory allocation failed");
            exit(EXIT_FAILURE);
        }

        current_row[0] = 1.0;

        // Calculate coefficients: C(i, k) = C(i-1, k-1) + C(i-1, k)
        for (int j = 1; j < i; ++j) {
            current_row[j] = prev_row[j - 1] + prev_row[j];
        }

        current_row[i] = 1.0;

        // Free the memory of the previous row and update the pointer
        free(prev_row);
        prev_row = current_row;
        prev_size = current_size;
    }

    return prev_row;
}

// --- Display Functions ---

void display_polynomial(const double* coeffs, int n) {
    printf("\nThe polynomial (x+1)^%d is:\n", n);
    for (int i = 0; i <= n; ++i) {
        double coeff = coeffs[i];
        int exponent = n - i;

        if (i > 0 && coeff > 0) {
            printf(" + ");
        }

        if (exponent == 0) {
            printf("%g", coeff);
        } else if (exponent == 1) {
            if (coeff != 1.0)
                printf("%g", coeff);
            printf("x");
        } else {
            if (coeff != 1.0)
                printf("%g", coeff);
            printf("x^%d", exponent);
        }
    }
    printf("\n");
}

void evaluate_polynomial_steps(const double* coeffs, int n, double x) {
    printf("\nStep-by-step calculation for f(%g) = (%g+1)^%d:\n", x, x, n);

    double result = 0.0;
    // The coefficients are stored from C(n, 0) (for x^n) to C(n, n) (for x^0)

    for (int i = 0; i <= n; ++i) {
        double coeff = coeffs[i];
        int exponent = n - i;

        // Calculate term: coefficient * x^exponent
        double term_value = coeff * pow(x, exponent);

        // Display step
        if (i != 0) {
            printf(" +");
        } else {
            printf("  ");
        }
        printf(" %g * %g^%d = %g\n", coeff, x, exponent, term_value);
        result += term_value;
    }

    printf("Final result: %g\n", result);

    // Verification
    double direct_result = pow(x + 1, n);
    printf("Verification (x+1)^n: %g\n", direct_result);
}

int main(void) {
    int n_test;
    double x_test;

    printf("Enter the value for n: ");
    scanf("%d", &n_test);

    printf("Enter the value for x: ");
    scanf("%lf", &x_test);

    int count;
    double* coeffs_test;

    printf("=======================================================\n");
    printf("             Test Run for n=%d, x=%g (C)       \n", n_test, x_test);
    printf("=======================================================\n");

    // a) Generate coefficients and display polynomial
    coeffs_test = generate_coefficients(n_test, &count);
    printf("\na) Coefficients for n=%d:\n", n_test);
    for (int i = 0; i < count; ++i) {
        printf("%g ", coeffs_test[i]);
    }
    display_polynomial(coeffs_test, n_test);

    // b) Evaluate polynomial step-by-step
    evaluate_polynomial_steps(coeffs_test, n_test, x_test);

    // Free test memory
    free(coeffs_test);

    // --- Timing Run for n=100 ---
    int n_timing = 100;
    double* coeffs_timing;
    clock_t start, end;
    double cpu_time_used;

    printf("\n=======================================================\n");
    printf("         Timing Run for n=%d (C)        \n", n_timing);
    printf("=======================================================\n");

    start = clock();
    coeffs_timing = generate_coefficients(n_timing, &count);
    end = clock();

    cpu_time_used =
        ((double)(end - start)) / CLOCKS_PER_SEC * 1000.0;  // in milliseconds

    if (coeffs_timing != NULL) {
        printf("First 5 coefficients for n=%d: %g, %g, %g, %g, %g...\n",
               n_timing, coeffs_timing[0], coeffs_timing[1], coeffs_timing[2],
               coeffs_timing[3], coeffs_timing[4]);

        printf("Note: For large n, coefficients may lose precision.\n");
        printf("Execution time for coefficient generation (C): %gms\n",
               cpu_time_used);

        // Clean up
        free(coeffs_timing);
    } else {
        printf("Coefficient generation failed for n=%d.\n", n_timing);
    }

    return 0;
}
