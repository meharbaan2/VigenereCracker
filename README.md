# VigenèreCracker 🕵️‍♂️

VigenèreCracker is a C project that **automates breaking ciphertext encrypted with the classical Vigenère cipher**.  
It demonstrates key cryptanalysis techniques by estimating the key length, recovering the keyword, and decrypting the ciphertext to plaintext.  
This project is ideal for students and enthusiasts studying **historical ciphers and cryptanalysis methods**.

---

## ✨ Features
- Accept ciphertext as a **string** or from a **file**.  
- Automatic **key length estimation** using classical techniques.  
- **Keyword recovery** from ciphertext.  
- **Decryption** of ciphertext to plaintext.  
- **Modular design** for easy testing, modification, and extension.

---

## 🛠️ Code Structure

- `main()`
  - Prints the ciphertext.
  - Finds probable key length using `findKeyLength()`.
  - Allocates memory dynamically for the keyword.
  - Recovers keyword using `findKeyword()`.
  - Decrypts ciphertext using `decryptVigenere()`.
  - Frees allocated memory.

- **Helper Functions**  
  - `findKeyLength(ciphertext)` – Estimates probable key length.  
  - `findKeyword(ciphertext, keyLength, keyword)` – Recovers keyword.  
  - `decryptVigenere(ciphertext, keyword)` – Decrypts ciphertext using derived keyword.  
  - `read_ciphertext(filename, ciphertext, max_size)` – Optional: read ciphertext from a file instead of hardcoding.

---

## 🚀 Usage

Example workflow:  
1. Ciphertext is printed.  
2. Probable key length is determined.  
3. Keyword is derived.  
4. Plaintext is output.

**Example Output:**
Ciphertext: LXFOPVEFRNHR
Estimated key length: 3
Derived keyword: CAR
Plaintext: LEAVEATDAWN

---

## ⚠️ Notes
- Works best with **sufficiently long ciphertexts**; short texts make key length estimation unreliable.  
- Supports **file-based input** for convenience.  
- Intended for **educational purposes** in cryptography and classical cipher analysis.  
