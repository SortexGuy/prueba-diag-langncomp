#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <time.h>

void panic(const char* message) {
    fprintf(stderr, "# Panic: %s\n", message);
    abort();  // Terminates the program abnormally
}

void warn(const char* message) {
    fprintf(stderr, "# Warn: %s\n", message);
}

bool validateStrFEN(char* fen_str) {
    if (fen_str == NULL) {
        warn("Invalid null string!!");
        return false;
    }

    char* fen_copy = strdup(fen_str);
    if (fen_copy == NULL) {
        warn("Memory allocation failed!!");
        return false;
    }

    char* fields[6];
    int field_count = 0;
    char* p = fen_copy;

    for (int i = 0; i < 5; i++) {
        fields[i] = p;
        char* space = strchr(p, ' ');
        if (space == NULL) {
            free(fen_copy);
            warn("Not enough fields!!");
            return false;
        }
        *space = '\0';
        p = space + 1;
        field_count++;
    }
    fields[5] = p;
    field_count++;

    if (strchr(p, ' ') != NULL) {
        // too many fields
        free(fen_copy);
        warn("Too many fields!!");
        return false;
    }

    if (field_count != 6) {
        free(fen_copy);
        warn("Invalid. FEN must have 6 fields!!");
        return false;
    }

    // Field 1: Piece placement
    char* piece_placement = fields[0];
    int rank_count = 1;
    int current_rank_sum = 0;
    for (size_t i = 0; i < strlen(piece_placement); i++) {
        char c = piece_placement[i];
        if (c == '/') {
            if (current_rank_sum != 8) {
                free(fen_copy);
                warn("Each rank must sum to 8!!");
                return false;
            }
            rank_count++;
            current_rank_sum = 0;
        } else if (isdigit(c)) {
            if (c == '0') {  // '0' is not a valid digit in FEN piece placement
                free(fen_copy);
                warn("\'0\' is not a valid digit in FEN piece placement!!");
                return false;
            }
            current_rank_sum += (c - '0');
        } else if (strchr("pnbrqkPNBRQK", c) != NULL) {
            current_rank_sum++;
        } else {
            free(fen_copy);
            warn("Invalid character in piece placement!!");
            return false;
        }
    }
    if (rank_count != 8 || current_rank_sum != 8) {
        free(fen_copy);
        warn("Must have 8 ranks and the last rank must sum to 8!!");
        return false;
    }

    // Field 2: Active color
    char* active_color = fields[1];
    if (strlen(active_color) != 1 ||
        (active_color[0] != 'w' && active_color[0] != 'b')) {
        free(fen_copy);
        warn("Invalid active color!!");
        return false;
    }

    // Field 3: Castling availability
    char* castling = fields[2];
    if (strcmp(castling, "-") != 0) {
        size_t len = strlen(castling);
        if (len > 4) {
            free(fen_copy);
            warn("Too many chars in castling field!!");
            return false;
        }
        int k = 0, q = 0, K = 0, Q = 0;
        for (size_t i = 0; i < len; i++) {
            switch (castling[i]) {
                case 'K':
                    if (K++) {
                        free(fen_copy);
                        return false;
                    }
                    break;
                case 'Q':
                    if (Q++) {
                        free(fen_copy);
                        return false;
                    }
                    break;
                case 'k':
                    if (k++) {
                        free(fen_copy);
                        return false;
                    }
                    break;
                case 'q':
                    if (q++) {
                        free(fen_copy);
                        return false;
                    }
                    break;
                default:
                    free(fen_copy);
                    warn("Invalid castling character!!");
                    return false;
            }
        }
    }

    // Field 4: En passant target square
    char* en_passant = fields[3];
    if (strcmp(en_passant, "-") != 0) {
        if (strlen(en_passant) != 2) {
            free(fen_copy);
            warn("Invalid en passant square length!!");
            return false;
        }
        if (en_passant[0] < 'a' || en_passant[0] > 'h') {
            free(fen_copy);
            warn("Invalid file for en passant!!");
            return false;
        }
        if (!((active_color[0] == 'w' && en_passant[1] == '6') ||
              (active_color[0] == 'b' && en_passant[1] == '3'))) {
            free(fen_copy);
            warn("Invalid rank for en passant!!");
            return false;
        }
    }

    // Field 5: Halfmove clock
    char* halfmove_clock = fields[4];
    for (size_t i = 0; i < strlen(halfmove_clock); i++) {
        if (!isdigit(halfmove_clock[i])) {
            free(fen_copy);
            warn("Halfmove clock must be a number!!");
            return false;
        }
    }
    int halfmove_val = atoi(halfmove_clock);
    if (halfmove_val < 0) {
        free(fen_copy);
        warn("Halfmove clock must be non-negative!!");
        return false;
    }

    // Field 6: Fullmove number
    char* fullmove_number = fields[5];
    for (size_t i = 0; i < strlen(fullmove_number); i++) {
        if (!isdigit(fullmove_number[i])) {
            free(fen_copy);
            warn("Fullmove number must be a number!!");
            return false;
        }
    }
    int fullmove_val = atoi(fullmove_number);
    if (fullmove_val <= 0) {
        free(fen_copy);
        warn("Fullmove number must be positive!!");
        return false;
    }

    free(fen_copy);
    return true;  // FEN is valid
}

// Forsyth–Edwards Notation (FEN)
int main(void) {
    // char* fen_str = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0
    // 1";
    char* fen_str = "rnbqkbnr/ppppppp/6/8/8/8/PPPPPPP/RNBQKBNR w Kkq - 0 0";
    bool valid = validateStrFEN(fen_str);

    printf("Validated \"%s\"\n", fen_str);
    if (valid) {
        printf("successfully");
    } else {
        printf("wrongly");
    }
}
