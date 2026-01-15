#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "user.h"





//Function to display welcome ASCII art logo
void displayLogo() {
    setColor(COLOR_CYAN);
    printf("\n");
    printf("   ____      _                ____           _ _    _ _   \n");
    printf("  / ___|   _| |__   ___ _ __ |_  _|__   ___ | | | _(_) |_ \n");
    printf(" | |  | | | | '_ \\ / _ \\ '__| | |/ _ \\ / _ \\| | |/ / | __|\n");
    printf(" | |__| |_| | |_) |  __/ |  | | | (_) | (_) | |   <| | |_ \n");
    printf("  \\____\\__, |_.__/ \\___|_|  |_|_|\\___/ \\___/|_|_|\\_\\_|\\__|\n");
    printf("        |___/                                         \n");
    printf("\n");
    resetColor();
    setColor(COLOR_YELLOW);
    printf("          === CYBERSECURITY TOOLKIT PROJECT ===\n");
    resetColor();
    setColor(COLOR_GREEN);
    printf("               Your Security, Our Priority\n");
    resetColor();
    printf("\n");
}

//Function to initialize date files
void initializeDateFiles(){
    FILE *fp; //File pointer
    int hasError = 0; //Flag for error

    //Check and create users.txt if doesn't exist
    fp = fopen("../data/users.txt", "a"); //Open file in append mode, if doesn't exist, it will be created
    if (fp != NULL) {
        fclose(fp);
    }
    else {
        setColor(COLOR_RED);
        printf("Error: Could not create/access users.txt file.\n");
        resetColor();
        hasError = 1;
    }

    //Check and create admin.txt if doesn't exist
    fp = fopen("../data/admin.txt", "a"); //Open file in append mode, if doesn't exist, it will be created
    if (fp != NULL) {
        fclose(fp);
    }
    else {
        setColor(COLOR_RED);
        printf("Error: Could not create/access admin.txt file.\n");
        resetColor();
        hasError = 1;
    }

    //Check and create transaction.txt if doesn't exist
    fp = fopen("../data/transaction.txt", "a"); //Open file in append mode, if doesn't exist, it will be created
    if (fp != NULL) {
        fclose(fp);
    }
    else {
        setColor(COLOR_RED);
        printf("Error: Could not create/access transaction.txt file.\n");
        resetColor();
        hasError = 1;
    }

    //Check and create admin_otp.txt if doesn't exist
    //if exist open it and put a random otp in new line
    //if doesn't exist create it and put a random otp in new line
    fp = fopen("../data/otp/admin_otp.txt", "r"); //Open file in read mode

    if (fp == NULL) {
        fp = fopen("../data/otp/admin_otp.txt", "w"); //Open file in write mode, if doesn't exist, it will be created
        if (fp != NULL) {
            int otp = generateOTP();
            fprintf(fp, "%d", otp);
            fclose(fp);
            setColor(COLOR_MAGENTA);
            printf("\n*** FIRST TIME SETUP ***\n");
            resetColor();
            pressEnterToContinue();
        }else{
            setColor(COLOR_RED);
            printf("Error: Could not create/access admin_otp.txt file.\n");
            resetColor();
            hasError = 1;
        }
    }else{
        //if exist open it and put a random otp in new line
        fclose(fp);
        fp = fopen("../data/otp/admin_otp.txt", "a"); //Open file in append mode
        int otp = generateOTP();
        fprintf(fp, "\n%d", otp);
        fclose(fp);
    }
}

//Main program entry point
int main() {
    int choice; //Variable to store user's choice
    int running = 1; //Flag to control the main loop
    User loggedInUser; //Variable to store the logged-in user
    char dateTime[30]; //Variable to store current date and time

    //Initialize date files on first run
    initializeDateFiles();

    //Main program Loop
    while (running) {
        clearScreen(); //Clear console screen

        displayLogo(); //Display logo

        //Display current date and time
        getCurrentDateTime(dateTime, sizeof(dateTime));
        setColor(COLOR_CYAN);
        printf("Current Date/Time: %s\n\n", dateTime);
        resetColor();

        //Display menu options
        setColor(COLOR_BLUE);
        printf("===========================================\n");
        resetColor();
        printf("1. Register yourself securely\n");
        printf("2. Login to your account\n");
        printf("3. Exit and Logout\n");
        setColor(COLOR_BLUE);
        printf("===========================================\n");
        resetColor();
        printf("Enter your choice (1/2/3): ");
        scanf("%d", &choice); //Read user's choice
        getchar(); //Clear new line from input buffer

        //Handle user's choice
        switch (choice) {
            case 1:
                // Registration submenu
                clearScreen();
                setColor(COLOR_YELLOW);
                printf("\n=== Registration Menu ===\n");
                resetColor();
                printf("1. Register as a User\n");
                printf("2. Register as an Admin\n");
                printf("3. Back to Main Menu\n");
                printf("Enter your choice (1/2/3): ");

                int regChoice;
                scanf("%d", &regChoice); //Read user's choice for registration submenu
                getchar(); //Clear new line from input buffer

                if (regChoice == 1) {
                    registerNormalUser(); //Call function to register a normal user
                }
                else if (regChoice == 2) {
                    registerAdmin(); //Call function to register an admin user
                }
                else if (regChoice == 3) {
                    continue; //Skip to main menu
                }
                else{
                    setColor(COLOR_RED);
                    printf("Invalid choice. Please try again.\n");
                    resetColor();
                }
                break;

            case 2:
                loggedInUser = login(); //Call function to log in and get logged-in user
                if (loggedInUser.name[0] != '\0') { //Check if name is not empty, indicates successful login
                    //Login Successful
                    if (loggedInUser.isAdmin == 1) { //Check if logged-in user is admin
                        adminMenu(&loggedInUser); //Call function to display admin menu, takes address of logged-in user as argument
                    }else{
                        userMenu(&loggedInUser); //Call function to display user menu, takes address of logged-in user as argument
                    }
                }
                break;

            case 3:
                //Exit program
                printf("\nThank you for using CyberSecurity Toolkit Pro!\n");
                printf("Stay safe and secure!\n");
                printf("Goodbye!\n");
                running = 0; //Set running flag to 0 to exit loop
                break;
                
            default:
                //Invalid choice
                setColor(COLOR_RED);
                printf("Invalid choice. Please enter 1, 2, or 3.\n");
                pressEnterToContinue();
                break;
        }
    }
    
    return 0;
}