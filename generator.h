#ifndef GENERATOR_H
#define GENERATOR_H

void generate_variants_mt(char *base, int index, char *current, char **extras, int extra_count,
                          int verbose, int *attempt_count, int *found_flag);

#endif
