# VigenèreCracker

Overview
This project implements a Vigenère cipher cracker in C.
It automates the process of breaking ciphertext encrypted with the Vigenère cipher by:
Estimating the key length
Deriving the keyword
Decrypting the ciphertext
The implementation demonstrates classical cryptanalysis techniques, making it a practical tool for studying historical ciphers and cryptanalysis methods.

Features:
Input ciphertext as a string (or read from a file)
Automatic key length detection
Keyword recovery from ciphertext
Decryption of ciphertext to plaintext
Modular design for easy testing and extension

Code Structure:
main()
Prints ciphertext
Finds key length using findKeyLength()
Dynamically allocates memory for the keyword
Recovers keyword using findKeyword()
Decrypts ciphertext with decryptVigenere()
Frees allocated memory

Helper Functions:
findKeyLength(ciphertext): Estimates probable key length
findKeyword(ciphertext, keyLength, keyword):	Recovers keyword from ciphertext
decryptVigenere(ciphertext, keyword):	Decrypts ciphertext using derived keyword
read_ciphertext(filename, ciphertext, max_size):	(Optional) Reads ciphertext from file instead of hardcoding
Usage

Example workflow:
Ciphertext is printed
Probable key length is found
Keyword is derived
Plaintext is output

Example (Pseudo Output):
Ciphertext: LXFOPVEFRNHR
Estimated key length: 3
Derived keyword: CAR
Plaintext: LEAVEATDAWN

Notes: 
Works best with sufficiently long ciphertexts (short texts make key length guessing unreliable).
File-based input is supported with read_ciphertext() for convenience.
Intended for educational purposes in cryptography and cryptanalysis.
