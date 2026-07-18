#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>

/**
 * Flushes any remaining characters in the standard input buffer (stdin).
 */
void flush_input_buffer(void);

/**
 * Securely reads an integer value from the user, enforcing bounds.
 * Prompts the user again if input is invalid or out of bounds.
 * 
 * @param prompt Displayed text instructing the user.
 * @param min_val Minimum acceptable value.
 * @param max_val Maximum acceptable value.
 * @return Bounded integer value.
 */
int read_int_secure(const char* prompt, int min_val, int max_val);

/**
 * Securely reads a float value from the user, enforcing bounds.
 * Prompts the user again if input is invalid or out of bounds.
 * 
 * @param prompt Displayed text instructing the user.
 * @param min_val Minimum acceptable value.
 * @param max_val Maximum acceptable value.
 * @return Bounded float value.
 */
float read_float_secure(const char* prompt, float min_val, float max_val);

/**
 * Securely reads a string from the user, preventing buffer overflow.
 * Removes trailing newlines and flushes extra input if the buffer was filled.
 * 
 * @param prompt Displayed text instructing the user.
 * @param buffer Buffer where string will be stored.
 * @param max_len Size of the buffer (including null-terminator).
 */
void read_string_secure(const char* prompt, char* buffer, size_t max_len);

#endif /* COMMON_H */
