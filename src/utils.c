#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <conio.h> // For _getch() on Windows
#include <windows.h> // For console text color
#include "utils.h"

//Function to set console text color (Windows)
void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

//Function to reset console text color (Windows)
void resetColor() {
    setColor(COLOR_RESET);
}

//Function to validate password strength
// Checks for: 8+ chars, uppercase, lowercase, digits, special symbols
// Returns 1 if password is strong, 0 if weak
int validatePassword(const char* password) {
    int length = strlen(password);
    int hasUpper = 0; //Flag for uppercase letter
    int hasLower = 0; //Flag for lowercase letter
    int hasDigit = 0; //Flag for digit
    int hasSymbol = 0; //Flag for special symbol

    //Check if password is at least 8 characters long
    if (length < 8) {
        setColor(COLOR_RED);
        printf("Password must be at least 8 characters long.\n");
        resetColor();
        return 0;
    }
    
    //Check each character in the password
    for (int i = 0; i < length; i++) {
        if(isupper(password[i])) {
            hasUpper = 1; //Found uppercase letter
        }
        else if(islower(password[i])) {
            hasLower = 1; //Found lowercase letter
        }
        else if(isdigit(password[i])) {
            hasDigit = 1; //Found digit
        }
        else if(strchr("!@#$%^&*()_-+=[]{}|;:',.<>?/", password[i]) != NULL) {
            hasSymbol = 1; //Found special symbol
        }
    }

    //Check if all requirements are met
    if (!hasUpper){
        setColor(COLOR_RED);
        printf("Password must contain at least one uppercase letter (A-Z).\n");
        resetColor();
        return 0;
    }
    if (!hasLower){
        setColor(COLOR_RED);
        printf("Password must contain at least one lowercase letter (a-z).\n");
        resetColor();
        return 0;
    }
    if (!hasDigit){
        setColor(COLOR_RED);
        printf("Password must contain at least one digit (0-9).\n");
        resetColor();
        return 0;
    }
    if (!hasSymbol){
        setColor(COLOR_RED);
        printf("Password must contain at least one special symbol (!@#$%^&* etc.).\n");
        resetColor();
        return 0;
    }

    //If all requirements are met, return 1 (strong password)
    return 1;
}

//Function to mask password input with asterisks
//User types password, but only see '*' on screen
void maskPassword(char* password, int maxLength) {
    int i = 0;
    char ch;

    //Read characters one by one
    while(1){
        ch = getch(); //Get character without displaying it on screen

        //If enter key is pressed, end input
        if (ch == 13) { //13 is the ASCII code for Enter key
            password[i] = '\0'; //Null-terminate the string
            printf("\n"); //Move to the next line
            break;
        }
        //If backspace key is pressed, delete the last character
        else if (ch == 8 && i > 0) { //8 is the ASCII code for Backspace and i>0 to prevent deleting the first character
            i--;
            printf("\b \b"); //Move back, erase the character, and move back again
        }
        //If regular character is pressed and not at max length, add it to the password
        else if (i < maxLength - 1 && ch != 8) {
            password[i] = ch;
            i++;
            printf("*");  //Display asterisk instead of the character        
        }
    }
}

//Function to clear console screen
void clearScreen() {
    system("cls");  //Windows command to clear screen
}

// Function to pause and wait for user to press Enter
void pressEnterToContinue() {
    printf("Press Enter to continue...");
    fflush(stdout); // Ensure message is displayed immediately
    int ch;
    while ((ch = _getch()) != '\r'); // '\r' is Enter key (carriage return)
}

// Function to generate a random 4-digit OTP
// Returns a number between 1000 and 9999
int generateOTP() {
    srand(time(NULL)); //Seed the random number generator with current time
    return rand() % 9000 + 1000; //Generate a random number between 1000 and 9999
}

// Function to get current date and time as formatted string
// Buffer should be at least 30 characters
void getCurrentDateTime(char* buffer, int size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    
    // Format: YYYY-MM-DD HH:MM:SS
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t);
}

// Function to Log transactions to the transaction history file
// Formate: username|service_name|cost|date_time|balance_after_transaction
void logTransaction(const char* username, const char* service_name, float cost, float balanceAfter) {
    FILE *fp = fopen("../data/transaction.txt", "a");
    if (fp == NULL) {
        fp = fopen("../data/transaction.txt", "w"); // Create the file if it doesn't exist
        if (fp == NULL) {
            setColor(COLOR_RED);
            printf("Warning! Could not log transaction.\n");
            resetColor();
            return;
        }
    }

    char dateTime[30];
    getCurrentDateTime(dateTime, sizeof(dateTime));
    fprintf(fp, "%s|%s|%.2f|%s|%.2f\n", username, service_name, cost, dateTime, balanceAfter);
    fclose(fp);
}