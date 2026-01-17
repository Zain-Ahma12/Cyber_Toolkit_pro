#include <stdio.h>
#include <string.h>
#include "user.h"
#include "utils.h" // For menu functions
#include "services.h" // For using services functions

// Display user menu
void userMenu(User *user) {
    int choice; // Variable to store user's choice
    char dateTime[30]; // Variable to store current date and time

    while (1) {
        clearScreen(); // Clear console screen

        // Display current date and time
        getCurrentDateTime(dateTime, sizeof(dateTime)); // Get current date and time and store it in the dateTime variable
        setColor(COLOR_CYAN);
        printf("\n === CYBERSECURITY TOOLKIT PRO ===\n");
        resetColor();
        printf("Date/Time: %s\n", dateTime);
        setColor(COLOR_YELLOW);
        printf("\n=== User Menu ===\n");
        resetColor();
        setColor(COLOR_GREEN);
        printf("Hello, %s!\n", user->name);
        resetColor();
        setColor(COLOR_CYAN);
        printf("Current Balance: %.2f\n", user->balance);
        resetColor();

        printf("1. Encrypt/Decrypt Text\n");
        printf("2. File Integrity Check\n");
        printf("3. Password Tools\n");
        printf("4. File Shredder\n");
        printf("5. IP Analyzer\n");
        printf("6. Text to Hex Converter\n");
        printf("7. Number Converter\n");
        printf("8. Simple Hash Generator\n");
        printf("9. Add balance\n");
        printf("10. View Account Info\n");
        printf("11. Transation History\n");
        printf("12. Change Password\n");
        printf("13. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character from buffer

        switch (choice) { // First check Balance then call the function then deduct balance
            case 1:
                if (checkBalance(user, 10.0)){ encryptDecypt(); deductBalance(user, 10.0, "Encrypt/Decrypt Text"); }
                break;
            case 2:
                if (checkBalance(user, 10.0)){ fileIntegrity(); deductBalance(user, 10.0, "File Integrity Check"); }
                break;
            case 3:
                if (checkBalance(user, 10.0)){ passwordTool(); deductBalance(user, 10.0, "Password Tools"); }
                break;
            case 4:
                if (checkBalance(user, 10.0)){ fileShredder(); deductBalance(user, 10.0, "File Shredder"); }
                break;
            case 5:
                if (checkBalance(user, 10.0)){ ipAnalyzer(); deductBalance(user, 10.0, "IP Analyzer"); }
                break;
            case 6:
                if (checkBalance(user, 10.0)){ textToHex(); deductBalance(user, 10.0, "Text to Hex Converter"); }
                break;
            case 7:
                if (checkBalance(user, 10.0)){ numberConverter(); deductBalance(user, 10.0, "Number Converter"); }
                break;
            case 8:
                if (checkBalance(user, 10.0)){ simpleHashGenerator(); deductBalance(user, 10.0, "Simple Hash Generator"); }
                break;
            case 9:
                addBalance(user);
                break;
            case 10:
                viewAccountInfo(user);
                break;
            case 11:
                viewTransactionHistory(user);
                break;
            case 12:
                changePassword(user);
                break;
            case 13:
                setColor(COLOR_YELLOW);
                printf("\nLogging out...\n");
                resetColor();
                pressEnterToContinue();
                return; // Exit the user menu loop
            default:
                setColor(COLOR_RED);
                printf("Invalid choice. Please try again.\n");
                resetColor();
                pressEnterToContinue();
                
        }
    }
}


// Check if user has enough balance for a service
int checkBalance(User *user, float cost) {
    if (user->balance < cost) {
        setColor(COLOR_RED);
        printf("Insufficient balance. Please add balance to your account.\n");
        resetColor();
        pressEnterToContinue();
        return 0;
    }
    return 1;
}

// Deduct service cost from user balance and update file
void deductBalance(User *user, float amount, const char* serviceName) {
    user->balance -= amount;
    updateBalanceInFile(user);
    
    // Log the transaction
    logTransaction(user->name, serviceName, amount, user->balance); // Log the transaction in the transaction history file

    setColor(COLOR_GREEN);
    printf("Service cost of %.2f has been deducted from your account.\n", amount);
    resetColor();
    pressEnterToContinue();
}

// Add funds to user account

void addBalance(User *user) {
    float amount;
    printf("Enter the amount to add: ");
    scanf("%f", &amount);
    
    if (amount <= 0){
        setColor(COLOR_RED);
        printf("Invalid amount. Please enter a positive value.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    user->balance += amount;
    updateBalanceInFile(user);
    
    // Log the transaction with negative cost (it's a deposit)
    logTransaction(user->name, "Deposit", 0.0, user->balance); // Log the transaction in the transaction history file 

    setColor(COLOR_GREEN);
    printf("Amount of %.2f has been added to your account.\n", amount);
    printf("Your current balance is: %.2f\n", user->balance);
    resetColor();
    pressEnterToContinue();
}

// Update user balance in users.txt
void updateBalanceInFile(User *user) {
    FILE *fp = fopen("../data/users.txt", "r");
    FILE *temp = fopen("../data/user_temp.txt", "w");
    char line[150];
    char username[50];
    char password[50];
    float balance;

    if (fp == NULL || temp == NULL){
        setColor(COLOR_RED);
        printf("Warning! Could not open users files.\n");
        resetColor();
        if (fp) fclose(fp); // Close the file if it was successfully opened
        if (temp) fclose(temp); // Close the file if it was successfully opened
        pressEnterToContinue();
        return;
    }

    while (fgets(line, sizeof(line), fp)) { // Read a line from the file and store it in 'line'
        if (sscanf(line, "%[^|]|%[^|]|%f", username, password, &balance) == 3) { // Parse the line to extract username, password, and balance
            if (strcmp(username, user->name) == 0) { // Check if the username matches the user's name
                fprintf(temp, "%s|%s|%.2f\n", username, password, user->balance); // Write the updated balance to the temporary file
            } else {
                fprintf(temp, "%s\n", line); // Write the original line to the temporary file
            }
        } else {
            fprintf(temp, "%s\n", line); // Write the original line to the temporary file
        }
    }

    fclose(fp);
    fclose(temp);
    remove("../data/users.txt"); // Delete the original users.txt file
    rename("../data/user_temp.txt", "../data/users.txt"); // Rename the temporary file to users.txt 
}


// Display details of user account information
void viewAccountInfo(User *user) {
    clearScreen();
    printf("\n=============================================\n");
    printf("                    Account Information\n");
    printf("=============================================\n");
    printf("Username:                %s\n", user->name);
    printf("Account Type:            %s\n", user->isAdmin ? "Admin" : "User");
    printf("Current Balance:         %.2f\n", user->balance);
    printf("=============================================\n");
    printf("\nAccount Status: Active\n");
    printf("\nServices Avaliable:\n");
    printf("  1. Encrypt/Decrypt             -$10.00\n");
    printf("  2. File Integrity Check        -$15.00\n");
    printf("  3. Password Tools              -$5.00\n");
    printf("  4. File Shredder               -$20.00\n");
    printf("  5. IP Analyzer                 -$8.00\n");
    printf("  6. Text to Hex Converter       -$3.00\n");
    printf("  7. Number Converter           -$3.00\n");
    printf("  8. Simple Hash Generator       -$6.00\n");
    printf("=============================================\n");
    pressEnterToContinue();
}

// View transaction history for the user
void viewTransactionHistory(User *user) {
    FILE *fp = fopen("../data/transaction.txt", "r");
    if (fp == NULL){
        setColor(COLOR_RED);
        printf("\n=============================================\n");
        printf("           TRANSACTION HISTORY\n");
        printf("=============================================\n");
        printf("No transaction history found.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    char line[150];
    char username[50];
    char serviceName[50];
    char dateTime[30];
    float cost;
    float balanceAfter;
    int count = 0; // Counter for transaction of the login user
    int found = 0;

    // First, count the transaction for this user (login user)
    while (fgets(line, sizeof(line), fp)) { // Read a line from the file and store it in 'line'
        if (sscanf(line, "%[^|]|%[^|]|%f|%[^|]|%f", username, serviceName, &cost, dateTime, &balanceAfter) == 5) { // Parse the line to extract username, service_name, cost, date_time, and balance_after_transaction
            if (strcmp(username, user->name) == 0) { // Check if the username matches the user's name
                count++;
            }
        }
    }

    // Reset file pointer to the beginning of the file
    rewind(fp); // rewind() sets the file pointer to the beginning of the file

    printf("\n=============================================\n");
    printf("           TRANSACTION HISTORY\n");
    printf("=============================================\n");
    printf("Username: %s\n", user->name);
    printf("Number of transactions: %d\n", count);
    printf("=============================================\n");
    
    if (count == 0){
        printf("No transaction history found.\n");
        pressEnterToContinue();
        return;
    }

    printf("Service Name   | Cost   | Date Time   | Balance After Transaction\n");
    printf("%-20s|%-10s|%-20s|%-20s\n", "Service Name", "Cost", "Date Time", "Balance After Transaction");
    printf("-------------------------------------------------------------------------------------\n");

    // Display last 10 transaction (or all if less than 10)
    int displayCount = 0;
    int maxDisplay = (count > 10)? 10 : count;
    int skipCount = (count > 10)? (count - 10) : 0;
    int currentCount = 0;

    while (fgets(line, sizeof(line), fp)) { // Read a line from the file and store it in 'line'
        if (sscanf(line, "%[^|]|%[^|]|%f|%[^|]|%f", username, serviceName, &cost, dateTime, &balanceAfter) == 5) { // Parse the line to extract username, service_name, cost, date_time, and balance_after_transaction
            if (strcmp(username, user->name) == 0) { // Check if the username matches the user's name
                currentCount++;
                if (currentCount >= skipCount){
                    printf("%-20s|%-10.2f|%-20s|%-20.2f\n", serviceName, cost, dateTime, balanceAfter);
                    displayCount++;
                    found = 1;
                }
            }
        }
    }

    printf("=============================================================\n");
    if (count > 10){
        printf("Showing last 10 transactions out of %d.\n", count);
    }

    fclose(fp);
    pressEnterToContinue();
}


// Change user password
void changePassword(User *user) {
    clearScreen();
    printf("\n=============================================\n");
    printf("           CHANGE PASSWORD\n");
    printf("=============================================\n");
    
    char oldPassword[50];
    char newPassword[50];
    char confirmPassword[50];

    // Prompt for old password
    printf("Enter old password: ");
    maskPassword(oldPassword, sizeof(oldPassword));

    // Verify old password
    if (strcmp(oldPassword, user->password) != 0) {
        setColor(COLOR_RED);
        printf("Incorrect old password.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Prompt for new password
    printf("Enter new password: ");
    maskPassword(newPassword, sizeof(newPassword));

    // Validate new password strength
    if (!validatePassword(newPassword)) {
        setColor(COLOR_RED);
        printf("Password change failed! Password is too weak.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Prompt for confirm password
    printf("Confirm new password: ");
    maskPassword(confirmPassword, sizeof(confirmPassword));

    // Validate confirm password
    if (strcmp(newPassword, confirmPassword) != 0) {
        setColor(COLOR_RED);
        printf("Password change failed! Passwords do not match.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    // Update password in user struct
    FILE *fp = fopen("../data/users.txt", "r");
    FILE *temp = fopen("../data/user_temp.txt", "w");
    char line[150];
    char username[50];
    char password[50];
    float balance;

    if (fp == NULL || temp == NULL){
        setColor(COLOR_RED);
        printf("Warning! Could not open users files.\n");
        resetColor();
        if (fp) fclose(fp); // Close the file if it was successfully opened
        if (temp) fclose(temp); // Close the file if it was successfully opened
        pressEnterToContinue();
        return;
    }

    // Read all users and update the password for the current user
    while (fgets(line, sizeof(line), fp)) { // Read a line from the file and store it in 'line'
        if (sscanf(line, "%[^|]|%[^|]|%f", username, password, &balance) == 3) { // Parse the line to extract username, password, and balance
            if (strcmp(username, user->name) == 0) { // Check if the username matches the user's name
                fprintf(temp, "%s|%s|%f\n", username, newPassword, balance); // Write the updated line to the temporary file
            } else {
                fprintf(temp, "%s|%s|%f\n", username, password, balance); // Write the original line to the temporary file
            }
        }
    }

    fclose(fp);
    fclose(temp);

    // Replace users.txt with user_temp.txt
    remove("../data/users.txt");
    rename("../data/user_temp.txt", "../data/users.txt");

    setColor(COLOR_GREEN);
    printf("=============================================\n");
    printf("Password changed successfully!\n");
    printf("=============================================\n");
    resetColor();
    pressEnterToContinue();
}



        



