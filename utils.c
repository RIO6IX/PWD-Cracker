#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include "utils.h"

int split_input(char *input, char **tokens) {
    int count = 0;
    char *token = strtok(input, ";");
    while (token && count < 10) {
        tokens[count++] = token;
        token = strtok(NULL, ";");
    }
    return count;
}

int is_number(const char *str) {
    for (int i = 0; str[i]; i++) {
        if (!isdigit(str[i])) return 0;
    }
    return 1;
}

void build_extras(char *birthday, char **extras, int *count) {
    extras[(*count)++] = birthday;

    const char *symbols = "@#_$-";
    for (int i = 0; i < (int)strlen(symbols); i++) {
        char *tmp = malloc(128);
        snprintf(tmp, 128, "%c%s", symbols[i], birthday);
        extras[(*count)++] = tmp;
    }
}
