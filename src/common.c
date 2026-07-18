#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void flush_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Discard characters */
    }
}

int read_int_secure(const char* prompt, int min_val, int max_val) {
    int val;
    int result;
    while (1) {
        printf("%s", prompt);
        result = scanf("%d", &val);
        if (result == 1) {
            if (val >= min_val && val <= max_val) {
                flush_input_buffer(); // clear potential extra characters
                return val;
            } else {
                printf("[Error] Input out of range (%d to %d). Please try again.\n", min_val, max_val);
                flush_input_buffer();
            }
        } else {
            if (result == EOF || feof(stdin) || ferror(stdin)) {
                printf("\n[System] Standard input EOF or error. Exiting.\n");
                exit(EXIT_FAILURE);
            }
            printf("[Error] Invalid integer format. Please try again.\n");
            flush_input_buffer(); // clear invalid characters from buffer
        }
    }
}

float read_float_secure(const char* prompt, float min_val, float max_val) {
    float val;
    int result;
    while (1) {
        printf("%s", prompt);
        result = scanf("%f", &val);
        if (result == 1) {
            if (val >= min_val && val <= max_val) {
                flush_input_buffer(); // clear potential extra characters
                return val;
            } else {
                printf("[Error] Input out of range (%.2f to %.2f). Please try again.\n", min_val, max_val);
                flush_input_buffer();
            }
        } else {
            if (result == EOF || feof(stdin) || ferror(stdin)) {
                printf("\n[System] Standard input EOF or error. Exiting.\n");
                exit(EXIT_FAILURE);
            }
            printf("[Error] Invalid decimal format. Please try again.\n");
            flush_input_buffer(); // clear invalid characters
        }
    }
}

void read_string_secure(const char* prompt, char* buffer, size_t max_len) {
    if (max_len == 0) return;
    
    printf("%s", prompt);
    if (fgets(buffer, (int)max_len, stdin) != NULL) {
        // Strip trailing newline character if present
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            // Buffer was filled and newline was left in stdin. Flush it.
            flush_input_buffer();
        }
    } else {
        buffer[0] = '\0';
    }
}
