#include "vigenere_crack.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DISPLACEMENT 30
#define IC_HARMONIC_EPS 0.003
/* Cosets that are (approximately) monoalphabetic English sit near ~0.065; merged
   polyalphabetic text is ~0.04–0.05. Averaging IC *increases* with many harmonics
   (e.g. L=30 can beat L=3 when the true period divides L), so we take the smallest
   period whose average IC already looks like solved streams, not the global max. */
#define IC_COSSET_ENGLISHISH 0.055
#define IC_COSSET_SHORT_TEXT 0.048
#define NLETTERS_SHORT 100
#define MIN_LETTERS_PER_COSET_LONG 8
#define MIN_LETTERS_PER_COSET_SHORT 4

static int gcd_int(int a, int b)
{
    a = a < 0 ? -a : a;
    b = b < 0 ? -b : b;
    while (b != 0)
    {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static int g_vigenere_verbose = 1;

void vigenere_set_verbose(int verbose)
{
    g_vigenere_verbose = verbose != 0;
}

static void vdbg(const char* fmt, ...)
{
    if (!g_vigenere_verbose)
        return;
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
}

static double englishFreq[26] = {
    8.12, 1.49, 2.78, 4.25, 12.02, 2.23, 2.02, 6.09, 6.97, 0.15,
    0.77, 4.03, 2.41, 6.75, 7.51, 1.93, 0.10, 5.99, 6.33, 9.06,
    2.76, 0.98, 2.36, 0.15, 1.97, 0.07
};

static double calculateChiSquared(int* observed, int total);
static char findBestShift(char* substring, int length);

int findKeyLength(char* ciphertext)
{
    int length = (int)strlen(ciphertext);
    double avgICByLen[MAX_DISPLACEMENT + 1];
    double peakIC = -1.0;
    int nLetters = 0;
    for (int i = 0; i < length; i++)
    {
        if (isalpha((unsigned char)ciphertext[i]))
            nLetters++;
    }
    int minPerCoset = (nLetters < NLETTERS_SHORT) ? MIN_LETTERS_PER_COSET_SHORT : MIN_LETTERS_PER_COSET_LONG;
    double icThreshold = (nLetters < NLETTERS_SHORT) ? IC_COSSET_SHORT_TEXT : IC_COSSET_ENGLISHISH;

    vdbg("Analyzing key length:\n");
    for (int keyLen = 1; keyLen <= MAX_DISPLACEMENT; keyLen++)
    {
        double avgIC = 0.0;

        for (int shift = 0; shift < keyLen; shift++)
        {
            int freq[26] = { 0 };
            int count = 0;
            int letterIndex = 0;

            for (int i = 0; i < length; i++)
            {
                if (!isalpha((unsigned char)ciphertext[i]))
                    continue;

                if ((letterIndex % keyLen) == shift)
                {
                    char c = toupper((unsigned char)ciphertext[i]);
                    if (c >= 'A' && c <= 'Z')
                    {
                        freq[c - 'A']++;
                        count++;
                    }
                }
                letterIndex++;
            }

            double ic = 0.0;
            if (count > 1)
            {
                for (int j = 0; j < 26; j++)
                    ic += (double)freq[j] * (freq[j] - 1);
                ic /= (double)count * (count - 1);
            }
            avgIC += ic;
        }

        avgIC /= keyLen;
        avgICByLen[keyLen] = avgIC;
        if (avgIC > peakIC)
            peakIC = avgIC;

        vdbg("Key length %d: Average IC = %.4f\n", keyLen, avgIC);
    }

    int likelyKeyLength = 1;
    int picked = 0;
    for (int keyLen = 1; keyLen <= MAX_DISPLACEMENT; keyLen++)
    {
        if (keyLen > 0 && nLetters / keyLen < minPerCoset)
            continue;
        if (avgICByLen[keyLen] >= icThreshold)
        {
            likelyKeyLength = keyLen;
            picked = 1;
            break;
        }
    }
    if (!picked)
    {
        /* Short/noisy text: fall back to harmonics collapse near the IC peak. */
        int g = 0;
        for (int keyLen = 1; keyLen <= MAX_DISPLACEMENT; keyLen++)
        {
            if (avgICByLen[keyLen] >= peakIC - IC_HARMONIC_EPS)
                g = (g == 0) ? keyLen : gcd_int(g, keyLen);
        }
        likelyKeyLength = (g > 0) ? g : 1;
        if (likelyKeyLength == 1 && peakIC < icThreshold)
        {
            int bestL = 1;
            double best = avgICByLen[1];
            for (int keyLen = 2; keyLen <= MAX_DISPLACEMENT; keyLen++)
            {
                if (avgICByLen[keyLen] > best)
                {
                    best = avgICByLen[keyLen];
                    bestL = keyLen;
                }
            }
            likelyKeyLength = bestL;
        }
    }

    vdbg("\nLikely key length: %d (IC = %.4f)\n", likelyKeyLength, avgICByLen[likelyKeyLength]);
    return likelyKeyLength;
}

void findKeyword(char* ciphertext, int keyLength, char* keyword)
{
    int length = (int)strlen(ciphertext);

    for (int i = 0; i < keyLength; i++)
    {
        char* substring = (char*)malloc((size_t)length * sizeof(char));
        if (substring == NULL)
        {
            keyword[i] = 'A';
            continue;
        }

        int subLen = 0;
        int letterIndex = 0;

        for (int j = 0; j < length; j++)
        {
            if (!isalpha((unsigned char)ciphertext[j]))
                continue;

            if ((letterIndex % keyLength) == i && subLen < length)
                substring[subLen++] = ciphertext[j];

            letterIndex++;
        }

        if (subLen > 0)
            keyword[i] = findBestShift(substring, subLen);
        else
            keyword[i] = 'A';

        free(substring);
    }

    keyword[keyLength] = '\0';
    vdbg("Likely keyword: %s\n", keyword);
}

void decryptVigenereToBuffer(const char* ciphertext, const char* keyword, char* out, size_t outCap)
{
    int keyLength = (int)strlen(keyword);
    int length = (int)strlen(ciphertext);
    size_t o = 0;
    int keyPos = 0;

    for (int i = 0; i < length && o + 1 < outCap; i++)
    {
        if (isalpha((unsigned char)ciphertext[i]))
        {
            int shift = keyword[keyPos % keyLength] - 'A';
            keyPos++;
            char base = 'A';
            char decrypted = (char)((toupper((unsigned char)ciphertext[i]) - base - shift + 26) % 26 + base);
            out[o++] = decrypted;
        }
        else
        {
            out[o++] = ciphertext[i];
        }
    }
    out[o] = '\0';
}

void decryptVigenere(char* ciphertext, char* keyword)
{
    char stackBuf[8192];
    decryptVigenereToBuffer(ciphertext, keyword, stackBuf, sizeof stackBuf);
    if (g_vigenere_verbose)
        printf("\nDecrypted Text: %s\n", stackBuf);
}

static double calculateChiSquared(int* observed, int total)
{
    double chiSq = 0.0;
    if (observed == NULL || total <= 0)
        return 999999.0;

    for (int i = 0; i < 26; i++)
    {
        double expected = (englishFreq[i] / 100.0) * total;
        if (expected > 0)
        {
            double diff = observed[i] - expected;
            chiSq += (diff * diff) / expected;
        }
    }
    return chiSq;
}

static char findBestShift(char* substring, int length)
{
    double minChiSq = 999999.0;
    int bestShift = 0;

    for (int shift = 0; shift < 26; shift++)
    {
        int freq[26] = { 0 };
        int total = 0;

        for (int i = 0; i < length; i++)
        {
            if (isalpha((unsigned char)substring[i]))
            {
                char c = toupper((unsigned char)substring[i]);
                if (c >= 'A' && c <= 'Z')
                {
                    int shifted = (c - 'A' - shift + 26) % 26;
                    freq[shifted]++;
                    total++;
                }
            }
        }

        if (total > 0)
        {
            double chiSq = calculateChiSquared(freq, total);
            if (chiSq < minChiSq)
            {
                minChiSq = chiSq;
                bestShift = shift;
            }
        }
    }

    return (char)('A' + bestShift);
}
