#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "auth.h"
#include "user.h"  // authentication requires user information
#include "utils.h"

// Register a new normal user
// File format: username|password|balance
void registerNormalUser() {
    User newUser; // Variable to store new user information
    char password[50];
    float initialBalance;

    setColor(COLOR_YELLOW);
    printf("\n=== Register Normal User ===\n");
    resetColor();

    // Get username
    printf("Enter username: ");
    scanf("%s", newUser.name);
    getchar(); // Consume newline character from buffer

    // Get password with masking
    printf("Enter password: ");
    maskPassword(password, 50);

    // Validate password strength
    if (!validatePassword(password)) {
        setColor(COLOR_RED);
        printf("Registration failed! Password is too weak.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Copy validated password
    strcpy(newUser.password, password);

    // Get initial balance (optional)
    printf("Enter initial balance (or 0): ");
    scanf("%f", &initialBalance);
    getchar(); // Consume newline character from buffer
    newUser.balance = initialBalance;
    newUser.isAdmin = 0; // Set isAdmin flag to 0 for normal user

    // Check for duplicate username before saving
    FILE *checkFile = fopen("../data/users.txt", "r");
    if (checkFile != NULL) {
        char line[150];
        char existingName[50];
        while (fgets(line, sizeof(line), checkFile)) { // fgets() reads a line from the file
            sscanf(line, "%[^|]", existingName); // sscanf extracts the username from the line and stores it in existingName
            if (strcmp(existingName, newUser.name) == 0) { // strcmp() compares two strings and returns 0 if they are equal
                fclose(checkFile);
                setColor(COLOR_RED);
                printf("Registration failed! Username already exists.\n");
                resetColor();
                pressEnterToContinue();
                return;
            }
        }
        fclose(checkFile);
    }
    
    // Save user information to user.txt
    FILE *fp = fopen("../data/users.txt", "a"); // Open file in append mode
    if (fp == NULL) {
        setColor(COLOR_RED);
        printf("Registration failed! Could not open the file.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Write userdata: username|password|balance
    fprintf(fp, "%s|%s|%.2f\n", newUser.name, newUser.password, newUser.balance); // fprintf() formats and writes data to the file
    fclose(fp);
    
    setColor(COLOR_GREEN);
    printf("Registration successful!\n");
    resetColor();
    pressEnterToContinue();
}


// Register a new admin user
// File format: username|password
void registerAdmin() {
    User newUser; // Variable to store new admin information
    char password[50];
    int enteredOTP;
    int correctOTP;

    setColor(COLOR_YELLOW);
    printf("\n=== Register Admin User ===\n");
    resetColor();

    // Read the correct (last) OTP from the file
    FILE *otpFile = fopen("../data/otp/admin_otp.txt", "r");
    if (otpFile == NULL) {
        setColor(COLOR_RED);
        printf("Registration failed! Could not open the OTP file.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Read the last OTP from the file
    fscanf(otpFile, "%d", &correctOTP);
    fclose(otpFile);

    // Get username
    printf("Enter admin username: ");
    scanf("%s", newUser.name);
    getchar(); // Consume newline character from buffer

    // Check for duplicate username before saving
    FILE *checkFile = fopen("../data/admin.txt", "r");
    if (checkFile != NULL) {
        char line[150];
        char existingName[50];
        while (fgets(line, sizeof(line), checkFile)) { // fgets() reads a line from the file
            sscanf(line, "%[^|]", existingName); // sscanf extracts the username from the line and stores it in existingName
            if (strcmp(existingName, newUser.name) == 0) { // strcmp() compares two strings and returns 0 if they are equal
                fclose(checkFile);
                setColor(COLOR_RED);
                printf("Registration failed! Username already exists.\n");
                resetColor();
                pressEnterToContinue();
                return;
            }
        }
        fclose(checkFile);
    }

    // Get password with masking
    printf("Enter password: ");
    maskPassword(password, 50);

    // Validate password strength
    if (!validatePassword(password)) {
        setColor(COLOR_RED);
        printf("Registration failed! Password is too weak.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Copy validated password
    strcpy(newUser.password, password);

    // Get OTP and verify
    printf("Enter OTP: ");
    scanf("%d", &enteredOTP);
    if (enteredOTP != correctOTP) {
        setColor(COLOR_RED);
        printf("Registration failed! Incorrect OTP.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Save admin information to admin.txt
    FILE *fp = fopen("../data/admin.txt", "a"); // Open file in append mode
    if (fp == NULL) {
        setColor(COLOR_RED);
        printf("Registration failed! Could not open the file.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Write userdata: username|password
    fprintf(fp, "%s|%s\n", newUser.name, newUser.password); // fprintf() formats and writes data to the file
    fclose(fp);
    
    setColor(COLOR_GREEN);
    printf("Registration successful!\n");
    resetColor();
    pressEnterToContinue();
}


// Login function - search both user.txt and admin.txt
// Return User struct with login status
User login() {
    User user; // Variable to store user information
    char enteredUsername[50]; // Variable to store entered username
    char enteredPassword[50]; // Variable to store entered password
    char fileLine[150]; // Variable to store line from file
    char fileUsername[50]; // Variable to store username from file
    char filePassword[50]; // Variable to store password from file
    float fileBalance; // Variable to store balance from file
    int loginSuccess = 0; // Flag to indicate successful login

    // Initialize user with empty name (indicate login failure)
    user.name[0] = '\0';

    setColor(COLOR_YELLOW);
    printf("\n=== Login ===\n");
    resetColor();

    // Get username
    printf("Enter username: ");
    scanf("%s", enteredUsername);
    getchar(); // Consume newline character from buffer

    // Get password with masking
    printf("Enter password: ");
    maskPassword(enteredPassword, 50);

    // First, try to find user in users.txt (normal user)
    FILE *userFile = fopen("../data/users.txt", "r");
    if (userFile != NULL) {
        while (fgets(fileLine, sizeof(fileLine), userFile)) { // fgets() reads a line from the file and stores it in fileLine
            // Parse line: username|password|balance
            sscanf(fileLine, "%[^|]|%[^|]|%f", fileUsername, filePassword, &fileBalance); // sscanf() extracts username, password, and balance from the line

            // Check if credentials match
            if (strcmp(enteredUsername, fileUsername) == 0 && strcmp(enteredPassword, filePassword) == 0) {
                // Login Successful - Update user struct
                strcpy(user.name, fileUsername);
                strcpy(user.password, filePassword);
                user.balance = fileBalance;
                loginSuccess = 1;
                break;
            }
        }
        fclose(userFile);
    }

    // If login failed, try to find admin in admin.txt
    if (!loginSuccess) {
        FILE *adminFile = fopen("../data/admin.txt", "r");
        if (adminFile != NULL) {
            while (fgets(fileLine, sizeof(fileLine), adminFile)) { // fgets() reads a line from the file and stores it in fileLine
                // Parse line: username|password
                sscanf(fileLine, "%[^|]|%[^\n]", fileUsername, filePassword); // sscanf() extracts username and password from the line
                
                // Check if credentials match
                if (strcmp(enteredUsername, fileUsername) == 0 && strcmp(enteredPassword, filePassword) == 0) {
                    // Login Successful - Update user struct
                    strcpy(user.name, fileUsername);
                    strcpy(user.password, filePassword);
                    user.balance = 0.0; // Admins don't have a balance
                    user.isAdmin = 1; // Admin user
                    loginSuccess = 1;
                    break;
                }
            }
            fclose(adminFile);
        }
    }

    // Display login status
    if (loginSuccess) {
        setColor(COLOR_GREEN);
        printf("Login successful! Welcome, %s.\n",user.name);
        resetColor();
    } else {
        setColor(COLOR_RED);
        printf("Login failed! Invalid username or password.\n");
        resetColor();
        user.name[0] = '\0'; // Set name to empty string to indicate login failure
    }

    pressEnterToContinue();
    return user;
}