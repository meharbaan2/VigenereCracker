#include "vigenere_crack.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Same convention as the cracker: key advances only on letters; other bytes pass through. */
static void encrypt_vigenere(const char* plain, const char* key, char* out, size_t cap)
{
    int kl = (int)strlen(key);
    int kp = 0;
    size_t o = 0;

    for (size_t i = 0; plain[i] != '\0' && o + 1 < cap; i++)
    {
        unsigned char ch = (unsigned char)plain[i];
        if (!isalpha(ch))
        {
            out[o++] = (char)ch;
            continue;
        }

        char c = toupper(ch);
        int sh = key[kp % kl] - 'A';
        kp++;
        out[o++] = (char)((c - 'A' + sh) % 26 + 'A');
    }
    out[o] = '\0';
}

static void letters_only_upper(const char* in, char* out, size_t cap)
{
    size_t o = 0;
    for (size_t i = 0; in[i] != '\0' && o + 1 < cap; i++)
    {
        if (isalpha((unsigned char)in[i]))
            out[o++] = (char)toupper((unsigned char)in[i]);
    }
    out[o] = '\0';
}

static int run_case(const char* name, const char* plaintext, const char* true_key)
{
    char cipher[16384];
    char decrypted[16384];
    char expLetters[16384];
    char gotLetters[16384];

    encrypt_vigenere(plaintext, true_key, cipher, sizeof cipher);

    vigenere_set_verbose(0);
    int gotLen = findKeyLength(cipher);
    char* keyword = (char*)malloc((size_t)(gotLen + 1));
    if (keyword == NULL)
    {
        printf("[FAIL] %s — out of memory\n", name);
        return 1;
    }
    findKeyword(cipher, gotLen, keyword);
    decryptVigenereToBuffer(cipher, keyword, decrypted, sizeof decrypted);

    letters_only_upper(plaintext, expLetters, sizeof expLetters);
    letters_only_upper(decrypted, gotLetters, sizeof gotLetters);

    int trueLen = (int)strlen(true_key);
    int okPlain = strcmp(gotLetters, expLetters) == 0;
    int okLen = gotLen == trueLen;

    if (okPlain && okLen)
    {
        printf("[PASS] %s — L=%d keyword=%s\n", name, gotLen, keyword);
        free(keyword);
        return 0;
    }

    printf("[FAIL] %s\n", name);
    printf("       expected L=%d, got L=%d\n", trueLen, gotLen);
    printf("       recovered keyword: %s\n", keyword);
    if (!okPlain)
    {
        printf("       letters mismatch (showing prefix)\n");
        printf("       exp: %.72s\n", expLetters);
        printf("       got: %.72s\n", gotLetters);
    }
    free(keyword);
    return 1;
}

int run_vigenere_tests(void)
{
    static const char kLongEnglish[] =
        "THE METHOD USES THE FACT THAT NATURAL LANGUAGE DOES NOT LOOK LIKE RANDOM LETTERS "
        "WHEN WE SPLIT THE CIPHERTEXT INTO STREAMS EACH STREAM WAS ENCRYPTED WITH A SINGLE "
        "SHIFT SO EACH STREAM SHOULD SHOW LETTER FREQUENCIES SIMILAR TO ENGLISH "
        "THE INDEX OF COINCIDENCE HELPS US GUESS HOW MANY STREAMS EXIST AND THEREFORE THE "
        "LENGTH OF THE KEY THAT WAS USED TO PROTECT THE ORIGINAL MESSAGE FROM ENEMY EYES "
        "ONCE THE LENGTH IS FOUND WE SOLVE EACH STREAM AS A SEPARATE CAESAR CIPHER USING "
        "CHI SQUARED TESTING AGAINST EXPECTED ENGLISH PROPORTIONS FOR EVERY LETTER "
        "THIS PROCESS BREAKS MANY HISTORICAL MESSAGES THAT ONCE SEEMED PERFECTLY SECURE "
        "BUT IT STILL REQUIRES ENOUGH TEXT FOR STATISTICS TO STABILIZE AND IT ASSUMES "
        "ORDINARY ENGLISH PROSE RATHER THAN CODE NAMES OR FOREIGN LANGUAGE TEXT BLOCKS";

    static const char kMixedSpacing[] =
        "THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG.  AGAIN: ATTACK AT DAWN!  "
        "THE METHOD USES THE FACT THAT NATURAL LANGUAGE DOES NOT LOOK LIKE RANDOM LETTERS "
        "WHEN WE SPLIT THE CIPHERTEXT INTO STREAMS EACH STREAM WAS ENCRYPTED WITH A SINGLE "
        "SHIFT SO EACH STREAM SHOULD SHOW LETTER FREQUENCIES SIMILAR TO ENGLISH";

    int failures = 0;

    failures += run_case("KEY on long English", kLongEnglish, "KEY");
    failures += run_case("LEMON on long English", kLongEnglish, "LEMON");
    failures += run_case("CRYPT on long English", kLongEnglish, "CRYPT");
    failures += run_case("Caesar (period 1)", kLongEnglish, "M");
    failures += run_case("Length 6 key", kLongEnglish, "ABCDEF");
    failures += run_case("Length 7 key", kLongEnglish, "VIGENER");
    failures += run_case("Mixed spacing / punctuation", kMixedSpacing, "KEY");

    /* Short text: statistics are weak; we only report outcome (often fails). */
    static const char kShort[] = "THEEAGLEHASLANDEDNOW";
    vigenere_set_verbose(0);
    int shortFail = run_case("Short text (statistical stress)", kShort, "KEY");
    if (shortFail)
        printf("       (short-text failure is expected sometimes — not counted)\n");
    else
        printf("       (short text unexpectedly passed — nice)\n");

    printf("\nSummary: %d failing case(s) on long / reliable tests.\n", failures);
    return failures;
}
