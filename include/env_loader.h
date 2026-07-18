#ifndef ENV_LOADER_H
#define ENV_LOADER_H

/**
 * Loads the environment variables from the specified file into memory.
 * 
 * @param filepath Path to the environment configuration file (e.g. ".env").
 * @return 1 if successfully loaded, 0 otherwise.
 */
int env_load(const char* filepath);

/**
 * Gets a string environment variable.
 * 
 * @param key The key to look up.
 * @param default_val The fallback value if key is not found.
 * @return The string value or default_val.
 */
const char* env_get_str(const char* key, const char* default_val);

/**
 * Gets an integer environment variable.
 * 
 * @param key The key to look up.
 * @param default_val The fallback value if key is not found.
 * @return The integer value or default_val.
 */
int env_get_int(const char* key, int default_val);

/**
 * Gets a double environment variable.
 * 
 * @param key The key to look up.
 * @param default_val The fallback value if key is not found.
 * @return The double value or default_val.
 */
double env_get_double(const char* key, double default_val);

/**
 * Frees any memory allocated by env_load.
 */
void env_free(void);

#endif /* ENV_LOADER_H */
