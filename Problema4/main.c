#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void panic(const char* message) {
    fprintf(stderr, "# Panic: %s\n", message);
    abort();
}

// --- Keyword Definitions ---
// Defines a structure to hold a C keyword and its Spanish translation.
typedef struct {
    const char* keyword;
    const char* translation;
} KeywordTranslation;

// An array of KeywordTranslation structs, acting as a dictionary.
// This list contains common C keywords.
KeywordTranslation translations[] = {
    {"auto", "automatico"},      {"break", "romper"},
    {"case", "caso"},            {"char", "caracter"},
    {"const", "constante"},       {"continue", "continuar"},
    {"default", "defecto"},       {"do", "hacer"},
    {"double", "doble"},         {"else", "si_no"},
    {"enum", "enumeracion"},     {"extern", "externo"},
    {"float", "flotante"},        {"for", "para"},
    {"goto", "ir_a"},            {"if", "si"},
    {"int", "entero"},          {"long", "largo"},
    {"register", "registro"},    {"return", "retornar"},
    {"short", "corto"},          {"signed", "con_signo"},
    {"sizeof", "tamano_de"},     {"static", "estatico"},
    {"struct", "estructura"},    {"switch", "segun"},
    {"typedef", "definir_tipo"},  {"union", "union"},
    {"unsigned", "sin_signo"},   {"void", "vacio"},
    {"volatile", "volatil"},     {"while", "mientras"}};

// --- File Handling ---
/**
 * @brief Reads an entire file into a dynamically allocated string.
 * @param filename The path to the file to read.
 * @return A pointer to the dynamically allocated buffer containing the file
 * content, or NULL if an error occurred. The caller is responsible for freeing
 * this buffer.
 */
char* read_file_to_memory(const char* filename) {
    // Open the file in read mode.
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Seek to the end of the file to determine its size.
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    // Rewind to the beginning of the file.
    fseek(file, 0, SEEK_SET);

    // Allocate a buffer to hold the entire file content + a null terminator.
    char* buffer = (char*)malloc(length + 1);
    if (buffer == NULL) {
        fclose(file);
        perror("Error allocating memory");
        return NULL;
    }

    // Read the file content into the buffer.
    fread(buffer, 1, length, file);
    // Add the null terminator to make it a valid C string.
    buffer[length] = '\0';

    // Close the file and return the buffer.
    fclose(file);
    return buffer;
}

// --- Translation Logic ---
/**
 * @brief Finds and translates C keywords within a string buffer.
 * It intelligently skips keywords found inside comments and string literals.
 * @param buffer The string buffer containing the C code to analyze.
 */
void find_and_translate(char* buffer) {
    char* current = buffer;  // A pointer to traverse the buffer.

    // Loop until the end of the buffer is reached.
    while (*current != '\0') {
        // --- Skip non-code parts (comments and strings) ---

        // Skip single-line comments (e.g., // ...).
        if (strncmp(current, "//", 2) == 0) {
            // Find the next newline character.
            current = strchr(current, '\n');
            if (current == NULL) break;  // End of buffer if no newline.
            continue;  // Continue to the next iteration of the main loop.
        }
        // Skip multi-line comments (e.g., /* ... */).
        if (strncmp(current, "/*", 2) == 0) {
            // Find the closing "*/".
            current = strstr(current, "*/");
            if (current == NULL) break;  // End of buffer if no closing tag.
            current += 2;                // Move past the "*/".
            continue;
        }
        // Skip string literals (e.g., "...")
        if (*current == '"') {
            current++;  // Move past the opening quote.
            // Loop until the closing quote is found.
            while (*current != '\0' && *current != '"') {
                // Handle escaped quotes (e.g., \") so they don't end the string.
                if (*current == '\\') current++;
                current++;
            }
            if (*current == '"') current++;  // Move past the closing quote.
            continue;
        }

        // --- Keyword Detection ---

        // A potential keyword must be a "whole word".
        // It must start with a letter or underscore, and be preceded by a
        // non-alphanumeric character (or be at the start of the buffer).
        if ((current == buffer || !isalnum(*(current - 1))) &&
            (isalpha(*current) || *current == '_')) {
            char* word_start = current;
            // Advance the pointer until a non-alphanumeric character is found.
            while (isalnum(*current) || *current == '_') {
                current++;
            }

            // Check if the word is bounded by a non-alphanumeric character.
            if (!isalnum(*current)) {
                int length = current - word_start;
                char word[length + 1];
                strncpy(word, word_start, length);
                word[length] = '\0';

                // Compare the extracted word against our dictionary.
                for (size_t i = 0;
                     i < sizeof(translations) / sizeof(KeywordTranslation);
                     i++) {
                    if (strcmp(word, translations[i].keyword) == 0) {
                        printf(
                            "Found keyword: '%-8s' -> Translation: '%s'\n",
                            translations[i].keyword,
                            translations[i].translation);
                        break;  // Found a match, no need to check further.
                    }
                }
            }
        } else {
            // If not a keyword, just move to the next character.
            current++;
        }
    }
}

// --- Main Function ---
int main(int argc, char* argv[]) {
    // Expect the filename of the C file to be passed as an argument.
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename.c>\n", argv[0]);
        return 1;
    }

    // Read the file's content into dynamic memory.
    char* file_content = read_file_to_memory(argv[1]);
    if (file_content == NULL) {
        return 1;  // Exit if file reading failed.
    }

    printf("--- Translating keywords in %s ---\n", argv[1]);
    // Process the buffer to find and translate keywords.
    find_and_translate(file_content);
    printf("--- End of translation ---\n");

    // Free the dynamically allocated memory to prevent memory leaks.
    free(file_content);
    return 0;
}
