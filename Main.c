#include "vigenere_crack.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int run_vigenere_tests(void);

int main(int argc, char** argv)
{
    if (argc > 1 && strcmp(argv[1], "--test") == 0)
        return run_vigenere_tests();

    char ciphertext[] = "DAZFISFSPAAVQLSNPXYSZWXALCDAFGQUISATPHZGAMKTTFTCCFXKFCRGGIPFETZMMZOZDEADWVZWMWKVGQSOHQSVHPWFKLSLEASEPWHMJEGKPURVSXJXVBWVPOSDETEQTXOBZIKWCXLWNUOVJMJCLLOEOFAZENYMJILOYZEKAJEJAQDILAWEETUGKTZGQZVRMNOTQSEOTKTKAPBSTAMQVERMJEGJQUULGFJYGSPTPGTACMOECBXSESCIYUFFKVILLTWDKSZODFWFWEAAPQTFSTOIRAMPMCELRYELQSYVBAWMOSDELMUJMYJKPPKZUKWAMZJMLSEVJQTGLAVOVVXHVWQLIEUYSZEAXHUSPZOGMUZQCIMVZUVWIFJJHPVVXFSETZEDF";
    printf("Ciphertext: %s\n\n", ciphertext);

    int keyLength = findKeyLength(ciphertext);

    char* keyword = (char*)malloc((size_t)(keyLength + 1) * sizeof(char));
    if (keyword == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    findKeyword(ciphertext, keyLength, keyword);
    decryptVigenere(ciphertext, keyword);

    free(keyword);
    return 0;
}
