#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "admin.h"
#include "user.h" // admin functions require user information
#include "utils.h" // For menu functions

// Display admin menu
void adminMenu(User *admin) {
    int choice;
    char dateTime[30]; // Variable to store current date and time

    while (1) {
        clearScreen(); // Clear console screen
        
        getCurrentDateTime(dateTime, sizeof(dateTime)); // Get current date and time
        setColor(COLOR_CYAN);
        printf("\n === CYBERSECURITY TOOLKIT PRO ===\n");
        resetColor();
        printf("Date/Time: %s\n", dateTime);
        setColor(COLOR_MAGENTA);
        printf("\n=== Admin Menu ===\n");
        resetColor();
        printf("1. View All Users\n");
        printf("2. Update Users (Balance or )\n");
        printf("3. View User Statistics\n");
        printf("4. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character from buffer

        switch (choice) {
            case 1:
                viewAllUsers();
                break;
            case 2:
                updateUsers();
                break;
            case 3:
                viewStatsDashboard();
                break;
            case 4:
                setColor(COLOR_YELLOW);
                printf("\nLogging out...\n");
                resetColor();
                pressEnterToContinue();
                return;
            default:
                setColor(COLOR_RED);
                printf("\nInvalid choice. Please try again.\n");
                resetColor();
                pressEnterToContinue();
            
        }
    }
}

// View all register users from users.txt
void viewAllUsers() {
    FILE *fp = fopen("../data/users.txt", "r");
    char line[150];
    char username[50];
    char password[50];
    float balance;
    int count = 0; // Counter for user count

    if (fp == NULL) {
        setColor(COLOR_RED);
        printf("Warning! Could not open users.txt file.\n");
        resetColor();
        pressEnterToContinue();
        return;
    }

    printf("\n--- All Users ---\n");
    while (fgets(line, sizeof(line), fp)) { // Read a line from the file and store it in 'line'
        if (sscanf(line, "%[^|]|%[^|]|%f", username, password, &balance) == 3) { // Parse the line to extract username, password, and balance
            printf("%d. Username: %s, Balance: %.2f\n", count, username, balance);
            count++;
        }
    }
    if (count == 0){
        setColor(COLOR_YELLOW);
        printf("\nNo registered users found.\n");
        resetColor();
    }

    fclose(fp);
    pressEnterToContinue();
}

// Update users balance or delete user account
void updateUsers() {
    char targetName[50];
    printf("Enter the username of the user to update/delete: ");
    scanf("%s", targetName);
    getchar(); // Consume newline character from buffer

    FILE *fp = fopen("../data/users.txt", "r");
    FILE *temp = fopen("../data/user_temp.txt", "w");
    char line[150];
    char username[50];
    char password[50];
    float balance;
    int found = 0; // Flag to indicate if user was found
    int choice;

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
            if (strcmp(username, targetName) == 0) { // Check if the username matches the target name
                found = 1;
                printf("\nUser found: %s | Balance: %.2f\n", username, balance);
                printf("1. Update Balance\n");
                printf("2. Delete User\n");
                printf("Enter your choice: ");
                scanf("%d", &choice);
                getchar(); // Consume newline character from buffer
                if (choice == 1){
                    printf("Enter new balance: ");
                    scanf("%f", &balance);
                    getchar(); // Consume newline character from buffer
                    fprintf(temp, "%s|%s|%.2f\n", username, password, balance);
                    printf("Balance updated successfully.\n");
                }else if (choice == 2){
                    printf("User deleted.\n");
                    // Do not write the deleted user to the temp file
                }else{
                    fprintf(temp, "%s|%s|%.2f\n", username, password, balance); // Write the user to the temp file
                }
            }else{
                fprintf(temp, "%s|%s|%.2f\n", username, password, balance); // Write the user to the temp file
            }
        }
    }

    fclose(fp);
    fclose(temp);
    remove("../data/users.txt"); // Delete the original file because it is no longer needed as the temp file contains the updated data
    rename("../data/user_temp.txt", "../data/users.txt"); // Rename the temp file to the original name because it contains the updated data
    if (!found){
        setColor(COLOR_YELLOW);
        printf("\nUser not found.\n");
        resetColor();
    }
    pressEnterToContinue();
}


// Display user statistics dashboard
void viewStatsDashboard() {
    FILE *fp = fopen("../data/users.txt", "r");
    char line[150];
    char username[50];
    char password[50];
    float balance;
    // Statistics variables
    char highestBalanceUser[50] = "N/A"; // Initialize with "N/A" to indicate not found as N/A is not a valid username
    float highestBalance = -1.0f; // Initialize with a negative value to indicate not found
    char lowestBalanceUser[50] = "N/A"; // Initialize with "N/A" to indicate not found
    float lowestBalance = 999999.0f; // Initialize with a large value to indicate not found
    float totalBalance = 0.0f; // Initialize with 0.0f to indicate not found
    int totalUsers = 0;

    if (fp == NULL){
        setColor(COLOR_RED);
        printf("Warning! Could not open users files.\n");
        resetColor();
        if (fp) fclose(fp); // Close the file if it was successfully opened
        pressEnterToContinue();
        return;
    }

    printf("\n");
    printf("\n======================================\n");
    printf("                USER STATISTICS\n");
    printf("======================================\n");
    while (fgets(line, sizeof(line), fp)) { // Read a line from the file and store it in 'line'
        if (sscanf(line, "%[^|]|%[^|]|%f", username, password, &balance) == 3) { // Parse the line to extract username, password, and balance
            totalUsers++;
            totalBalance += balance;
            
            //Track highest balance user
            if (balance > highestBalance) {
                highestBalance = balance;
                strcpy(highestBalanceUser, username); // Copy the username to the highestBalanceUser array
            }

            //Track lowest balance user
            if (balance < lowestBalance) {
                lowestBalance = balance;
                strcpy(lowestBalanceUser, username); // Copy the username to the lowestBalanceUser array
            }
        }
    }

    fclose(fp);
    
    // Display statistics
    if (totalUsers == 0){
        setColor(COLOR_YELLOW);
        printf("\nNo registered users found.\n");
        resetColor();
    }else{
        printf("GENERAL STATISTICS\n");
        printf("Total Users: %d\n", totalUsers);
        printf("Total Balance (ALL USERS) : %.2f\n", totalBalance);
        printf("Average Balance per User: %.2f\n", totalBalance / totalUsers);

        printf("BALANCE STATISTICS\n");
        printf("Highest Balance: $%.2f (User: %s)\n", highestBalance, highestBalanceUser);
        printf("Lowest Balance: $%.2f (User: %s)\n", lowestBalance, lowestBalanceUser);

        printf("USER CATEGORIES\n");

        // Categorize users by balance
        int richUsers = 0, activeUsers = 0, lowBalanceUsers = 0, zeroBalanceUsers = 0;
        fp = fopen("../data/users.txt", "r");
        if (fp != NULL) {
            while (fgets(line, sizeof(line), fp)) { // Read a line from the file and store it in 'line'
                if (sscanf(line, "%[^|]|%[^|]|%f", username, password, &balance) == 3) { // Parse the line to extract username, password, and balance
                    if (balance > 1000.0f) richUsers++;
                    else if (balance > 200.0f) activeUsers++;
                    else if (balance > 0.0f) lowBalanceUsers++;
                    else zeroBalanceUsers++;
                }
            }
            fclose(fp);
        
            printf("High Balance Users (>= $1000): %d\n", richUsers);
            printf("Active Users ($20 - $99): %d\n", activeUsers);
            printf("Low Balance Users ($0.01 - $19.99): %d\n", lowBalanceUsers);
            printf("Zero Balance Users: %d\n\n", zeroBalanceUsers);
        }

        printf("INSIGHTS:\n");
        if (zeroBalanceUsers > totalUsers / 2) {
            setColor(COLOR_RED);
            printf("Warning! Over 50%% of users have zero balance.\n");
            resetColor();
        }
        if (totalBalance / totalUsers < 20.0f) {
            printf("Average balance is low. Consider promotional offers.\n");
        }
        if (richUsers > 0){
            printf("%d user(s) with high balance - active users.\n", richUsers);
        }
    }
    printf("\n");
    pressEnterToContinue();
    
}