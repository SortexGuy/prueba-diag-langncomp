// This is a test program
#include <stdio.h>

/*
  This is a multi-line comment.
  It contains keywords like int and for.
*/

int main(void) {
    // A string with a keyword: "while"
    const char* my_string = "this is not a while loop";

    for (int i = 0; i < 10; i++) {
        if (i % 2 == 0) {
            printf("Even: %d\n", i);
        } else {
            printf("Odd: %d\n", i);
        }
    }

    return 0;  // return is a keyword
}
