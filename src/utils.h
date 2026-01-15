#ifndef UTLIS_H
#define UTILS_H

//Color codes for Windows console
#define COLOR_RESET 7     //Default gray
#define COLOR_RED 12      //Red (error)
#define COLOR_GREEN 10    //Green (success)
#define COLOR_BLUE 9      //Blue (title)
#define COLOR_YELLOW 14   //Yellow (warning)
#define COLOR_MAGENTA 13  //Magenta (special)
#define COLOR_CYAN 11     //Cyan (info)
#define COLOR_WHITE 15    //Bright white

//Helper functions used throughout the program

//Function to set console text color (Windows)
void setColor(int color);

//Function to reset console text color (Windows)
void resetColor();

//Function to validate password strength
// Returns 1 if password is strong, 0 if weak
int validatePassword(const char* password);

//Function to mask password input with asterisks
//Displays '*' for each character in the password
void maskPassword(char* password, int maxLength);

//Function to clear console screen
void clearScreen();

//Function to pause program and wait for user to press Enter 
void pressEnterToContinue();

//Function to generate a random 4-digit OTP
//Returns a 4-digit number between 1000 and 9999
int generateOTP();

//Function to get the current date and time as a formatted string
void getCurrentDateTime(char* buffer, int size);

//Function to log a transaction to the transaction history file
void logTransaction(const char* username, const char* serviceName, float cost, float balanceAfter);

#endif //UTILS_H