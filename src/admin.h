#ifndef ADMIN_H // header guard, prevents multiple inclusion
#define ADMIN_H

#include "user.h" // admin functions require user information as admins have access to all user data

// Admin-specific operations

//Display admin menu
// Options: View users, Update users, Display userr statistics, Logout
void adminMenu(User *user);

//View all registered users from users.txt
void viewAllUsers();

//Update user balance or delete user account
void updateUsers();

//Display user statistics dashboard
void viewStatsDashboard();
#endif // ADMIN_H