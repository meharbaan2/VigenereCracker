#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void read_ciphertext(const char* filename, char* ciphertext, int max_size)
{
    FILE* file = fopen(filename, "r"); // Open the file in read mode
    if (!file) {
        printf("Error: Unable to open file %s\n", filename);
        exit(1);
    }

    int index = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF && index < max_size - 1) {
        if (isalpha(ch)) {  // Only store letters, ignore spaces/punctuation
            ciphertext[index++] = toupper(ch);
        }
    }
    ciphertext[index] = '\0'; // Null-terminate the string

    fclose(file);
}