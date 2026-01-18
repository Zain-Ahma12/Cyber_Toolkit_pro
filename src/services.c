#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h> // For tolower() and toupper() to convert between upper and lower case
#include <time.h> // For time_t and struct tm to get current date and time
#include "services.h"
#include "utils.h" // For menu functions

// Service 1: Encrypt/Decrypt using Caesar cipher
// Shifts each letter by a key value
void encryptDecypt() {
    char text[500]; // Maximum input length is 500 characters
    int key; // Key value for encryption/decryption
    int choice; // Choice for encryption or decryption
    
    setColor(COLOR_CYAN);
    printf("\n=== Encrypt/Decrypt Tool ===\n");
    resetColor();
    printf("1. Encrypt\n");
    printf("2. Decrypt\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    getchar(); // Consume newline character from buffer

    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin); // Read full line from user and store it in 'text'
    text[strcspn(text, "\n")] = 0; // Remove newline character from 'text'

    printf("Enter shift key (1-25): ");
    scanf("%d", &key);
    
    // If decryption, reverse the key
    if (choice == 2) {
        key = -key;
    }

    // Apply Caesar cipher to each character in 'text'
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) { // Check if the character is a letter
            char base = isupper(text[i]) ? 'A' : 'a'; // Get the base character ('A' for uppercase, 'a' for lowercase)
            text[i] = (text[i] - base + key + 26) % 26 + base; // Apply encryption/decryption and wrap around if necessary
        }
    }

    setColor(COLOR_GREEN);
    printf("\nResult: %s\n", text);
    resetColor();
    //pressEnterToContinue();
}

// Service 2: File Integrity Check (simple checksum)
// Calculates a simple hash of file contents and compares two files
void fileIntegrity() {
    char fileName1[100]; // FileName1 is the first file to compare
    char fileName2[100]; // FileName2 is the second file to compare
    unsigned long checksum1 = 0; // Checksum for file1
    unsigned long checksum2 = 0; // Checksum for file2
    int ch; // Character read from file

    setColor(COLOR_CYAN);
    printf("\n=== File Integrity Checker ===\n");
    resetColor();
    
    /// First file
    printf("Enter the first file path: ");
    scanf("%s", fileName1);
    
    FILE *fp1 = fopen(fileName1, "rb"); // Open file in binary read mode because we're reading bytes
    if (fp1 == NULL) {
        setColor(COLOR_RED);
        printf("Error: Could not open file.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Calculate checksum for file1
    while ((ch = fgetc(fp1)) != EOF) { // Read characters from file until end of file using fgetc(), fgetc() returns EOF when end of file is reached
        checksum1 += ch; // Add character byte to checksum, if character is changed, checksum will be different
    }
    fclose(fp1);
    printf("First file checksum: %lu\n", checksum1); //lu for unsigned long

    /// Second file
    printf("Enter the second file path: ");
    scanf("%s", fileName2);
    
    FILE *fp2 = fopen(fileName2, "rb"); // Open file in binary read mode because we're reading bytes
    if (fp2 == NULL) {
        setColor(COLOR_RED);
        printf("Error: Could not open file.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Calculate checksum for file2
    while ((ch = fgetc(fp2)) != EOF) { // Read characters from file until end of file using fgetc(), fgetc() returns EOF when end of file is reached
        checksum2 += ch; // Add character byte to checksum, if character is changed, checksum will be different
    }
    fclose(fp2);
    printf("Second file checksum: %lu\n", checksum2); //lu for unsigned long

    // Compare checksums
    printf("\n--- Integrity Check Result ---\n");
    if (checksum1 == checksum2) {// if checksums are the same, files are identical
        setColor(COLOR_GREEN);
        printf("Files are identical - Protected from tampering!\n");
        printf("Both files have the same checksum: %lu\n", checksum1);
        resetColor();
    }else{
        setColor(COLOR_RED);
        printf("Files are different - Tampering detected!\n");
        printf("Proceed with caution!\n");
        printf("First file checksum: %lu\n", checksum1);
        printf("Second file checksum: %lu\n", checksum2);
        resetColor();
    }

    //pressEnterToContinue();
}

// Service 3: Password Tools
// Generate, check or get password suggestions
void passwordTool() {
    int choice;

    printf("\n=== Password Tools ===\n");
    printf("1. Generate strong password\n");
    printf("2. Check password strength\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    getchar(); // Consume newline character from buffer

    if (choice == 1) {
        // Generate random password
        char password[20];
        char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
        int len = sizeof(chars) - 1; // Length of the character array
        
        srand(time(NULL)); // Seed the random number generator with current time
        
        //Generate 12-character password
        for (int i = 0; i < 12; i++) {
            int index = rand() % len; // Generate a random index using rand() as rand() is a function that returns a random number between 0 and RAND_MAX, RAND_MAX is a macro defined in stdlib.h
            password[i] = chars[index]; // Assign a random character from the character array to the password
        }
        password[12] = '\0'; // Null-terminate the password string

        setColor(COLOR_GREEN);
        printf("\nGenerated password: %s\n", password);
        resetColor();

    }
    else if (choice == 2) {
        // Check password strength
        char password[50];
        printf("Enter password: ");
        fgets(password, sizeof(password), stdin); // Read full line from user and store it in 'password'
        password[strcspn(password, "\n")] = 0; // Remove newline character from 'password'

        if (validatePassword(password)) {
            setColor(COLOR_GREEN);
            printf("\nPassword is strong!\n");
            resetColor();
        } else {
            setColor(COLOR_RED);
            printf("\nPassword is weak!\n");
            resetColor();
        }
    }

    //pressEnterToContinue();
}

// Service 4: File Shredder (Secure Delete)
// Overwrites file with random data before deleting it
void fileShredder() {
    char fileName[100];

    printf("\n=== File Shredder ===\n");
    setColor(COLOR_RED);
    printf("Warning! This tool will permanently delete the file.\n");
    resetColor();
    printf("Enter the file path: ");
    scanf("%s", fileName);

    FILE *fp = fopen(fileName, "rb"); // Open file in binary read mode because we're reading bytes
    if (fp == NULL) {
        setColor(COLOR_RED);
        printf("Error: Could not open file.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Get file size
    fseek(fp, 0, SEEK_END); // Move file pointer to the end of the file
    long fileSize = ftell(fp); // Get current file position, which is the file size
    fseek(fp, 0, SEEK_SET); // Move file pointer back to the beginning of the file

    // Overwrite file with random data
    srand(time(NULL)); // Seed the random number generator with current time
    for(long i = 0; i < fileSize; i++) {
        fputc(rand() % 256, fp); // Generate a random byte and write it to the file using fputc(), fputc() writes a single character to a file
    }
    fclose(fp); // Close the file

    // Delete the file
    if (remove(fileName) == 0) { // remove() returns 0 if the file is successfully deleted
        setColor(COLOR_GREEN);
        printf("File deleted successfully.\n");
        resetColor();
    } else {
        setColor(COLOR_RED);
        printf("Error: Could not delete file.\n");
        resetColor();
    }
    //pressEnterToContinue();
}

// Service 5: IP Analyzer
// Analyze IP addresses class and type
void ipAnalyzer() {
    int o1, o2, o3, o4; // Four octets of the IP address, octets are numbers between 0 and 255

    printf("\n=== IP AddressAnalyzer ===\n");
    printf("Enter an IP address (e.g. 237.84.2.178): ");
    scanf("%d.%d.%d.%d", &o1, &o2, &o3, &o4);

    // Validate octets (0-255)
    if (o1 < 0 || o1 > 255 || o2 < 0 || o2 > 255 || o3 < 0 || o3 > 255 || o4 < 0 || o4 > 255) { // Check if any octet is out of range
        setColor(COLOR_RED);
        printf("Invalid IP address.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    printf("\n--- IP Analysis ---\n");
    printf("IP Address: %d.%d.%d.%d\n", o1, o2, o3, o4);

    // Determine IP class
/*
Here's a breakdown of the original classes:
Class A: For very large networks, using the first 8 bits for the network ID (range 1-126).
Class B: For medium-sized networks, using the first 16 bits for the network ID (range 128-191).
Class C: For small networks, using the first 24 bits for the network ID (range 192-223).
Class D: Reserved for multicast (sending to groups of devices), range 224-239.
Class E: Reserved for experimental use, range 240-255.
How to Identify the Class: Look at the first number (octet) in the IP address.
0-127: Class A
128-191: Class B
192-223: Class C
224-239: Class D
240-255: Class E
*/
    if(o1 >= 0 && o1 <= 127){ // Class A
        printf("IP Class: A\n");
        printf("It belong to very large networks\n");
    } else if (o1 >= 128 && o1 <= 191){ // Class B
        printf("IP Class: B\n");
        printf("It belong to medium-sized networks\n");
    } else if (o1 >= 192 && o1 <= 223){ // Class C
        printf("IP Class: C\n");
        printf("It belong to small networks\n");
    } else if (o1 >= 224 && o1 <= 239){ // Class D
        printf("IP Class: D\n");
        printf("Reserved for multicast (sending to groups of devices)\n");
    } else{ // Class E
        printf("IP Class: E\n");
        printf("Reserved for experimental use\n");
    }
    
    // Check if private IP
/*
Private IP address ranges are reserved blocks of IPv4 addresses for internal networks (homes, offices) and are not routable on the public internet, primarily falling into three categories: 10.0.0.0 – 10.255.255.255, 172.16.0.0 – 172.31.255.255, and 192.168.0.0 – 192.168.255.255, allowing for device communication within a local network without conflicting globally. 
The Three Private IPv4 Ranges (RFC 1918)
These ranges are defined by the Internet Assigned Numbers Authority (IANA) for private use. 
Class A: 10.0.0.0 to 10.255.255.255 (a large range, often used in enterprise networks).
Class B: 172.16.0.0 to 172.31.255.255 (a medium range, less common for home use).
Class C: 192.168.0.0 to 192.168.255.255 (the most common for home and small office networks, e.g., your router uses 192.168.1.1). 
*/
    if (o1 == 10 || (o1 == 172 && o2 >= 16 && o2 <= 31) || (o1 == 192 && o2 == 168)) {
        printf("This is a private IP address\n");
    } else {
        printf("This is not a private IP address\n");
    }
    //pressEnterToContinue();
}

// Service 6: Text to Hex Converter
// Converts text to hexadecimal representation
void textToHex() {
    char text[200];

    printf("\n=== Text to Hex Converter ===\n");
    printf("Enter the text: ");
    getchar(); // Consume newline character from buffer
    fgets(text, sizeof(text), stdin); // Read full line from user and store it in 'text'
    text[strcspn(text, "\n")] = 0; // Remove newline character from 'text'

    printf("Hexadecimal representation: ");
    for (int i = 0; text[i] != '\0'; i++) {
        printf("%02x", text[i]); //%02x is a format specifier that prints the character as a two-digit hexadecimal number
    }
    printf("\n");
    //pressEnterToContinue();
}

// Service 7: Binary/Decimal/Hex Converter
// Converts numbers between binary, decimal and hexadecimal
void numberConverter() {
    int choice;

    printf("\n=== Number Converter ===\n");
    printf("1. Decimal to Binary\n");
    printf("2. Decimal to Hexadecimal\n");
    printf("3. Binary to Decimal\n");
    printf("4. Hexadecimal to Decimal\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    
    if (choice == 1){
        int decimal;
        printf("Enter the decimal number: ");
        scanf("%d", &decimal);

        if (decimal == 0){
            printf("Binary representation: 0\n");
        } else {
            int binary[32]; // Array to store binary representation
            int i = 0;
            int temp = decimal;

            // Convert decimal to binary
            while (temp > 0) {
                binary[i] = temp % 2; // Store the remainder in the binary array
                temp /= 2;
                i++;
            }

            // Print binary representation
            printf("\nBinary representation: ");
            for (int j = i - 1; j >= 0; j--) { // Print the binary array in reverse
                printf("%d", binary[j]); 
            }
            printf("\n");
        }
    } else if (choice == 2){
        // Decimal to Hexadecimal
        int decimal;
        printf("Enter the decimal number: ");
        scanf("%d", &decimal);

        printf("Hexadecimal representation: %X\n", decimal); // %X is a format specifier that prints the decimal number as a hexadecimal number
    } else if (choice == 3){
        // Binary to Decimal
        char binary[33]; // Array to store binary representation
        printf("Enter the binary number: ");
        scanf("%s", &binary);

        int decimal = 0;
        int len = strlen(binary); // Get the length of the binary string
        int power = 1; // Power of 2

        // Covert from right to left
        for (int i = len - 1; i >= 0; i--) {
            if (binary[i] == '1') {
                decimal += power; // Add the current bit to the decimal number
            }
            power *= 2; // Multiply the power of 2 by 2
        }

        printf("Decimal representation: %d\n", decimal);
    } else if (choice == 4){
        // Hexadecimal to Decimal
        int hexDecimal;
        printf("Enter the hexadecimal number: ");
        scanf("%x", &hexDecimal);

        printf("Decimal representation: %d\n", hexDecimal);
    } else {
        printf("Invalid choice. Please try again.\n");
    }
    //pressEnterToContinue();
}

// Service 8: Simple Hash Generator
// Generates a simple hash for password or text using DJB2 algorithm
void simpleHashGenerator() {
    char text[200];

    printf("\n=== Simple Hash Generator ===\n");
    printf("Enter the text: ");
    getchar(); // Consume newline character from buffer
    fgets(text, sizeof(text), stdin); // Read full line from user and store it in 'text'
    text[strcspn(text, "\n")] = 0; // Remove newline character from 'text'

    //DJB2 hash algorithm
/*
The djb2 hash algorithm, created by Daniel J. Bernstein, is a simple, fast, and widely used non-cryptographic string hash function. It is popular for applications like hash tables due to its efficiency and good distribution of hash values. 
Algorithm Description
The core idea of the algorithm is a linear congruential generator (LCG)-like process, using the number 33 as a multiplier and 5381 as an initial seed value for the hash. The hash is iteratively updated for each character in the input string
Initialization: The hash variable is initialized to a prime number, 5381.
Iteration: The function iterates through each character (c) of the input string.
Hash Calculation: In each iteration, the hash is updated using the formula hash = hash * 33 + c. The bitwise operation (hash << 5) + hash is an optimized way of performing hash * 33 on some CPUs.
Return Value: The final value of hash is returned. Integer overflow is an expected part of the function's design. 
*/

    unsigned long hash = 5381;
    int c; // To store the current character
    int i = 0;

    while ((c = text[i++])){
        hash = ((hash << 5) + hash) + c; // Perform hash = hash * 33 + c
    }

    printf("\n--- Hash Result ---\n");
    printf("Original Text: %s\n", text);
    printf("Hash (DJB2): %lu\n", hash);
    printf("Hash (Decimal): %d\n", hash);

    //Also show a simpler hash for education purposes
    unsigned long simpleHash = 0; // Initialize the simple hash to 0
    for (int j = 0; text[j] != '\0'; j++) { // Iterate through each character in the text
        simpleHash += (unsigned char)text[j] * (j + 1); // Add the ASCII value of the character multiplied by the index because j+1 is the position of the character
    }

    printf("Simple Hash: %lu\n", simpleHash);

    setColor(COLOR_RED);
    printf("Note: This is only for educational purposes.\n");
    printf("Use SHA-256 or bcrypt for real security.\n");
    resetColor();

    //pressEnterToContinue();
}