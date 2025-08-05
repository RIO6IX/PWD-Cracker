#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "wordlist.h"
#include "generator.h"
#include <stdatomic.h>

void generate_variants_mt(char *base, int index, char *current, char **extras, int extra_count,
                          int verbose, int *attempt_count, int *found_flag) {
    if (*found_flag) return;

    if (base[index] == '\0') {
        current[index] = '\0';

        // Try raw current variant
        if (verbose) printf("[*] Trying: %s\n", current);
        __atomic_fetch_add(attempt_count, 1, __ATOMIC_RELAXED);
        if (check_in_wordlist(current)) {
            printf("[!] Match found: %s\n", current);
            *found_flag = 1;
            return;
        }

        // Try variant + each extra suffix (birthday combos)
        for (int i = 0; i < extra_count; i++) {
            if (*found_flag) return;

            char combo[256];
            snprintf(combo, sizeof(combo), "%s%s", current, extras[i]);
            if (verbose) printf("[*] Trying: %s\n", combo);
            __atomic_fetch_add(attempt_count, 1, __ATOMIC_RELAXED);
            if (check_in_wordlist(combo)) {
                printf("[!] Match found: %s\n", combo);
                *found_flag = 1;
                return;
            }
        }
        return;
    }

    current[index] = tolower(base[index]);
    generate_variants_mt(base, index + 1, current, extras, extra_count, verbose, attempt_count, found_flag);
    if (*found_flag) return;

    current[index] = toupper(base[index]);
    generate_variants_mt(base, index + 1, current, extras, extra_count, verbose, attempt_count, found_flag);
}
