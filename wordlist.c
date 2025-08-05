#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wordlist.h"

char *rockyou[MAX_WORDS];
int word_count = 0;

void load_wordlist(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening wordlist");
        exit(1);
    }

    char line[128];
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = 0;
        rockyou[word_count++] = strdup(line);
        if (word_count >= MAX_WORDS) break;
    }

    fclose(file);
}

int check_in_wordlist(const char *password) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(rockyou[i], password) == 0) return 1;
    }
    return 0;
}

void free_wordlist() {
    for (int i = 0; i < word_count; i++) {
        free(rockyou[i]);
    }
}
