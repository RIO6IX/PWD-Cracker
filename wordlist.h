#ifndef WORDLIST_H
#define WORDLIST_H

#define MAX_WORDS 1000000

void load_wordlist(const char *filename);
int check_in_wordlist(const char *password);
void free_wordlist();

#endif

