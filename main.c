#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "wordlist.h"
#include "generator.h"
#include "utils.h"

#define INPUT_BUFFER 1024
#define MAX_TOKENS 20
#define MAX_COMBO_LEN 512

// Globals
static int attempt_count = 0;
static int found_count = 0;  // count of matches found
static int verbose_mode = 0;

char *extras[40];
int extra_count = 0;

// Try variant with prefix+suffix combos like #name123, @Name!, etc.
void try_with_prefix_suffix(char *base_variant) {
    char *prefixes[] = {"", "#", "@", "!"};
    char *suffixes[] = {"", "123", "098", "123#", "098!"};
    int pcount = sizeof(prefixes) / sizeof(prefixes[0]);
    int scount = sizeof(suffixes) / sizeof(suffixes[0]);

    char guess[1024];
    for (int i = 0; i < pcount; i++) {
        for (int j = 0; j < scount; j++) {
            snprintf(guess, sizeof(guess), "%s%s%s", prefixes[i], base_variant, suffixes[j]);
            if (verbose_mode) printf("[*] Trying: %s\n", guess);
            attempt_count++;
            if (check_in_wordlist(guess)) {
                printf("[!] Match found: %s\n", guess);
                found_count++;
                // Do NOT return here, continue searching all possibilities
            }
        }
    }
}

// Recursive case variant generator
void generate_case_variants_mt(char *base, int index, char *current) {
    if (base[index] == '\0') {
        current[index] = '\0';

        // Try prefix+variant+suffix combos
        try_with_prefix_suffix(current);

        // Try current variant + birthday extras appended
        for (int i = 0; i < extra_count; i++) {
            char combo[1024];
            snprintf(combo, sizeof(combo), "%s%s", current, extras[i]);
            if (verbose_mode) printf("[*] Trying: %s\n", combo);
            attempt_count++;
            if (check_in_wordlist(combo)) {
                printf("[!] Match found: %s\n", combo);
                found_count++;
            }
        }
        return;
    }

    // Lowercase branch
    current[index] = tolower(base[index]);
    generate_case_variants_mt(base, index + 1, current);

    // Uppercase branch
    current[index] = toupper(base[index]);
    generate_case_variants_mt(base, index + 1, current);
}

// Wrapper for case variants generator
void generate_case_variants_and_check(char *base) {
    char buffer[1024];
    generate_case_variants_mt(base, 0, buffer);
}

// Generate all token combinations (subsets) in input order
void generate_token_combinations(char **tokens, int n, char **combo_tokens, int combo_len, int start, char *tokens_combined) {
    if (combo_len > 0) {
        tokens_combined[0] = '\0';
        for (int i = 0; i < combo_len; i++) {
            strcat(tokens_combined, combo_tokens[i]);
        }

        generate_case_variants_and_check(tokens_combined);
    }

    for (int i = start; i < n; i++) {
        combo_tokens[combo_len] = tokens[i];
        generate_token_combinations(tokens, n, combo_tokens, combo_len + 1, i + 1, tokens_combined);
    }
}

int main(int argc, char *argv[]) {
    verbose_mode = 0;
    if (argc == 2 && strcmp(argv[1], "-v") == 0) verbose_mode = 1;

    char input[INPUT_BUFFER];
    printf("Enter user info (name;birthday;email;...): ");
    if (!fgets(input, INPUT_BUFFER, stdin)) {
        fprintf(stderr, "Failed to read input.\n");
        return 1;
    }
    input[strcspn(input, "\r\n")] = 0;  // Remove newline

    if (strlen(input) == 0) {
        fprintf(stderr, "No input provided. Please enter data.\n");
        return 1;
    }

    char *tokens[MAX_TOKENS];
    int token_count = split_input(input, tokens);
    if (token_count == 0) {
        fprintf(stderr, "No tokens parsed from input.\n");
        return 1;
    }

    load_wordlist("/usr/share/wordlists/rockyou.txt");

    // Build extras from numeric tokens (birthdays, years)
    extra_count = 0;
    for (int i = 0; i < token_count; i++) {
        if (is_number(tokens[i])) {
            build_extras(tokens[i], extras, &extra_count);
        }
    }

    char *combo_tokens[MAX_TOKENS];
    char combined_buffer[MAX_COMBO_LEN];

    generate_token_combinations(tokens, token_count, combo_tokens, 0, 0, combined_buffer);

    printf("\n[+] Total Attempts: %d\n", attempt_count);
    printf("[+] Total Matches Found: %d\n", found_count);

    free_wordlist();
    for (int i = 1; i < extra_count; i++) free(extras[i]);

    if (found_count == 0) {
        printf("[-] No match found.\n");
    }

    return 0;
}
