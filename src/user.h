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

#endif //USER_H