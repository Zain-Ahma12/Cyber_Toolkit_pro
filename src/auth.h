#ifndef AUTH_H //header guard provents multiple inclusion
#define AUTH_H

#include "user.h" // authentication requires user information

// Authentication function for user registration and login

// Register a new normal user
// Prompts for username, password, and optional balance
// Save to userdatabase
void registerNormalUser();


// Register a new admin user
// Prompts for username, password, and OTP verification
// Save to admindatabase
void registerAdmin();


// Login function for both users and admins
// Return User struct with login status
// Set isAdmin flag based on user type
// Return user with name[0] = '\0' if login fails
User login();

#endif //AUTH_H