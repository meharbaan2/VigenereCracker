#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_DISPLACEMENT 30
#define ALPHABET_SIZE 26

// Function Prototypes
int countCoincidences(char* ciphertext, int displacement, int length);
int findKeyLength(char* ciphertext);
void findKeyword(char* ciphertext, int keyLength, char* keyword);
void decryptVigenere(char* ciphertext, char* keyword);

int main()
{
    char ciphertext[] = "INSXEDTLIIEFRXWPMHZMNEDYECAUXMTTHXFVTKGHGIQGPMYVKXULHJHPWQZSUHHSSSEFURHEQOEMLLLIPFDISVNWXCTQXOVFHHNEEMDXVJEGZAPYHGVTAJUEODKGHUANKRIIVCMGEWUPJVHGXTTBRITTKUYHHLKRUEUZEJNHJETHUKAESXYTJCLURUHDZLFWRAPEHDBIQRHLISRHJLJSPUXIEUZSJNFXIBSHNMTAORSXAQIIXHLILXOXRHIAYKIOAERIEHLSXPHDBIBHRSIPFKOWPWQSVTCDBIODLYLIOZKZFRZGWBLDJCXHRRMLEGZSNANKLFRRCRQLDTWBNGKBQEFZIEOWNISPHUTMEWUJBLOORXIWNXIEPGREIQZLJSFGWFSKKGFRWGMOLBNEETKKAIISNEODQGQFLBZLFPXXWFSWXMOGVPSINQUXJCHJQZSXXTSIVKEUTKKRFWVUJIIVSSUHHXWSEPGVSIDMIBNGYQJLHJVBTKKVSUHLYMLBXSUTHTPJTWRICOXTHFRWUSIEVGMESDBEHEOEMDAQZIMLBUYIAVZMOGVOXTMDQMOGOOJFJRRPZDLLJJCXRXGOUAWBSIUVFVLKCPUUKQFMEKVFVLKRPOKOWVPSUWFSKKABSDLXFRBUYSTLSITHHYXIEPGXFRVLEDTRZYNCRSTBNLURKAFQSGAORXSAGKWBGUKEUSSUVUOOJIWIHTSUPUKGJSHRCZOXTKBNGHIBUWOJVLEAXBSJGQFAVZLFYPGOFTKKQZOXCISEJUMOGWUWBYRNXIIVLIMLRCLFTXXRFDXVJSOPTSXHHXIPNWNIQRHZIYTRLFFIQMETEFURECRAWJNRXWPMHZLJNJUJFVLKWUHRAKISKKHJDQZWFEPVESTLIYMAURCLEHTXPAFQRPWOKHHEWNISEOGXJOQYLJPWNIGEORSXIVGRBBVUPVTHUYUSLJISAQESOEFGRTEHZLBTKKWHOWGKSEDZFMAFQFFAUJEODZKE";
    printf("Ciphertext: %s\n\n", ciphertext);

    // Step 1: Find the key length
    int keyLength = findKeyLength(ciphertext);

    // Step 2: Dynamically allocate memory for the keyword
    char* keyword = (char*)malloc((keyLength + 1) * sizeof(char));
    if (keyword == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Step 3: Find the keyword
    findKeyword(ciphertext, keyLength, keyword);

    // Step 4: Decrypt the ciphertext
    decryptVigenere(ciphertext, keyword);

    // Free dynamically allocated memory
    free(keyword);

    return 0;
}

// Function to find the key length using Kerckhoff's method
int findKeyLength(char* ciphertext)
{
    int length = strlen(ciphertext);
    int maxCoincidences = 0;
    int likelyKeyLength = 0;

    for (int d = 2; d <= MAX_DISPLACEMENT; d++)
    {
        int coincidences = countCoincidences(ciphertext, d, length);
        printf("Displacement: %0.2d, Coincidences: %d\n", d, coincidences);

        if (coincidences > maxCoincidences)
        {
            maxCoincidences = coincidences;
            likelyKeyLength = d;
        }
    }

    // Check if the likely key length is a multiple of a smaller displacement
    for (int d = 2; d < likelyKeyLength; d++)
    {
        if (likelyKeyLength % d == 0 && countCoincidences(ciphertext, d, length) > maxCoincidences * 0.8)
        {
            likelyKeyLength = d;
            break;
        }
    }

    printf("\nLikely key length: %d\n", likelyKeyLength);
    return likelyKeyLength;
}

// Function to count coincidences for a given displacement
int countCoincidences(char* ciphertext, int displacement, int length)
{
    int count = 0;
    for (int i = 0; i < length - displacement; i++)
    {
        if (ciphertext[i] == ciphertext[i + displacement])
        {
            count++;
        }
    }
    return count;
}

// Function to perform frequency analysis and find the keyword
void findKeyword(char* ciphertext, int keyLength, char* keyword)
{
    int length = strlen(ciphertext);
    for (int i = 0; i < keyLength; i++)
    {
        int frequency[ALPHABET_SIZE] = { 0 };
        for (int j = i; j < length; j += keyLength)
        {
            if (isalpha(ciphertext[j]))
            {
                frequency[tolower(ciphertext[j]) - 'a']++;
            }
        }

        // Find the most frequent letter in this position
        int maxFreq = 0;
        char likelyLetter = 'a';
        for (int k = 0; k < ALPHABET_SIZE; k++)
        {
            if (frequency[k] > maxFreq)
            {
                maxFreq = frequency[k];
                likelyLetter = 'a' + k;
            }
        }

        // Assume the most frequent letter corresponds to 'e'
        keyword[i] = (likelyLetter - 'e' + ALPHABET_SIZE) % ALPHABET_SIZE + 'a';
    }
    keyword[keyLength] = '\0'; // Null-terminate the keyword
    printf("Likely keyword: %s\n", keyword);
}

// Function to decrypt the ciphertext using the keyword
void decryptVigenere(char* ciphertext, char* keyword)
{
    int keyLength = strlen(keyword);
    int length = strlen(ciphertext);
    for (int i = 0; i < length; i++)
    {
        if (isalpha(ciphertext[i]))
        {
            char shift = tolower(keyword[i % keyLength]) - 'a';
            char base = islower(ciphertext[i]) ? 'a' : 'A';
            ciphertext[i] = (ciphertext[i] - base - shift + ALPHABET_SIZE) % ALPHABET_SIZE + base;
        }
    }
    printf("\nDecrypted Text: %s\n", ciphertext);
}