#ifndef USER_H //header guard, prevents multiple inclusion
#define USER_H

//User structure to store user information
//This structure holds all the data for both normal users and admin users
typedef struct {
    char name[50];        //Username (max 50 characters)
    char password[50];    //User password (max 50 characters)
    float balance;        //Account balance for purchasing services
    int isAdmin;          //Flag 0 for normal user, 1 for admin
} User;


//Function declarations for user operations
void userMenu(User *user);                               // Display and manage user menu
int checkBalance(User *user, float cost);                // Check if user has enough balance for a service
void deductBalance(User *user, float amount, const char* serviceName); // Deduct service cost from user balance and log transaction
void addBalance(User *user);                             // Add balance to user account
void updateBalanceInFile(User *user);                    // Save updated balance to file
void viewAccountInfo(User *user);                        // Display detailed account information
void viewTransactionHistory(User *user);                 // Display transaction history
void changePassword(User *user);                         // Change user password
#endif //USER_H