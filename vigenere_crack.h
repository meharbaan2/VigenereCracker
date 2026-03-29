#ifndef VIGENERE_CRACK_H
#define VIGENERE_CRACK_H

#include <stddef.h>

void vigenere_set_verbose(int verbose);

int findKeyLength(char* ciphertext);
void findKeyword(char* ciphertext, int keyLength, char* keyword);
void decryptVigenere(char* ciphertext, char* keyword);
void decryptVigenereToBuffer(const char* ciphertext, const char* keyword, char* out, size_t outCap);

#endif
