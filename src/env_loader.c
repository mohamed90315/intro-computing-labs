#include "env_loader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENV_VARS 64
#define MAX_VAR_NAME 128
#define MAX_VAR_VALUE 256

typedef struct {
    char name[MAX_VAR_NAME];
    char value[MAX_VAR_VALUE];
} EnvVar;

static EnvVar env_vars[MAX_ENV_VARS];
static int env_var_count = 0;

static char* trim_whitespace(char* str) {
    char* end;

    // Trim leading space
    while (isspace((unsigned char)*str)) {
        str++;
    }

    if (*str == 0) {
        return str;
    }

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) {
        end--;
    }

    // Write new null terminator character
    end[1] = '\0';

    return str;
}

int env_load(const char* filepath) {
    FILE* file = fopen(filepath, "r");
    if (!file) {
        // Fallback or warning if file is not found (will use code-level defaults)
        return 0;
    }

    char line[512];
    env_var_count = 0;

    while (fgets(line, sizeof(line), file) && env_var_count < MAX_ENV_VARS) {
        char* trimmed = trim_whitespace(line);
        
        // Skip comment lines and empty lines
        if (trimmed[0] == '#' || trimmed[0] == '\0') {
            continue;
        }

        // Find the delimiter '='
        char* equals = strchr(trimmed, '=');
        if (!equals) {
            continue;
        }

        *equals = '\0';
        char* key = trim_whitespace(trimmed);
        char* val = trim_whitespace(equals + 1);

        if (strlen(key) > 0 && strlen(key) < MAX_VAR_NAME && strlen(val) < MAX_VAR_VALUE) {
            strncpy(env_vars[env_var_count].name, key, MAX_VAR_NAME - 1);
            env_vars[env_var_count].name[MAX_VAR_NAME - 1] = '\0';
            
            strncpy(env_vars[env_var_count].value, val, MAX_VAR_VALUE - 1);
            env_vars[env_var_count].value[MAX_VAR_VALUE - 1] = '\0';
            
            env_var_count++;
        }
    }

    fclose(file);
    return 1;
}

const char* env_get_str(const char* key, const char* default_val) {
    for (int i = 0; i < env_var_count; i++) {
        if (strcmp(env_vars[i].name, key) == 0) {
            return env_vars[i].value;
        }
    }
    return default_val;
}

int env_get_int(const char* key, int default_val) {
    const char* val = env_get_str(key, NULL);
    if (val) {
        return atoi(val);
    }
    return default_val;
}

double env_get_double(const char* key, double default_val) {
    const char* val = env_get_str(key, NULL);
    if (val) {
        return atof(val);
    }
    return default_val;
}

void env_free(void) {
    env_var_count = 0;
}
