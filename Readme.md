# Cyber Toolkit Pro

A lightweight command-line C utility demonstrating file handling, user/admin management, simple transaction logging, and OTP authentication with persistent file-based storage.

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![C Standard](https://img.shields.io/badge/C-C11-blue.svg)](https://en.cppreference.com/w/c)
[![Platform](https://img.shields.io/badge/Platform-Windows%20|%20Linux%20|%20macOS-green.svg)](README.md)

---

## Table of Contents
- [Design Goals](#design-goals)
- [Features](#features)
- [Quick Start](#quick-start)
- [Requirements](#requirements)
- [Build](#build)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Modules Overview](#modules-overview)
- [Data Files & Security](#data-files--security)
- [Sample Output](#sample-output)
- [Testing](#testing)
- [Code Style](#code-style)
- [Contributing](#contributing)
- [License](#license)
- [Security Notes](#security-notes)
- [Changelog](#changelog)

---

## Design Goals
1. **Simplicity:** code is easy to read for learners — small functions and minimal abstractions.  
2. **Clarity:** functions are well-commented and behavior is explicit.  
3. **Portability:** builds on Linux, macOS, Windows (MSYS2/MinGW).  
4. **Safety (demo-grade):** clear warnings where production security improvements are needed.

---

## Features

✅ **User Management**
- Register and login as normal users or admins
- OTP-based admin authentication
- Change passwords securely

✅ **Admin Capabilities**
- View all registered users
- Update user balances
- Delete user accounts
- View system statistics

✅ **Transaction Logging**
- Automatic transaction logging for all services
- View personal transaction history
- Account balance tracking

✅ **File-Based Storage**
- Persistent data using text files
- No database dependencies
- Easy to inspect and debug

✅ **Cross-Platform**
- Tested on Windows (MSYS2 / MinGW)
- Linux and macOS compatible
- Standard C11 compilation

---

## Quick Start

```bash
# Clone or extract the project
cd simple_cyber_toolkit

# Build the project
make

# Run the application
make run

# Or run directly
./build/cyber_toolkit.exe      # Windows
./build/cyber_toolkit          # Linux/macOS
```

---

## Requirements

- **Compiler**: GCC (MinGW on Windows, system GCC on Linux)
- **C Standard**: C11 or higher
- **OS**: Windows (MSYS2/MinGW), Linux, or macOS
- **Build Tool**: GNU Make (optional, can compile manually)

### Installation

**Windows (MSYS2 / MinGW):**
```bash
# Install MSYS2 from https://www.msys2.org/
# In MSYS2 terminal:
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-make
```

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get update
sudo apt-get install build-essential
```

**macOS:**
```bash
xcode-select --install
```

---

## Build

### Using Makefile (Recommended)

```bash
# Build the project
make

# Clean build artifacts
make clean

# Build and run
make run
```

### Manual Compilation

```bash
# Windows
gcc -Wall -Wextra -O2 -std=c11 -I./src src/*.c -o build/cyber_toolkit.exe

# Linux/macOS
gcc -Wall -Wextra -O2 -std=c11 -I./src src/*.c -o build/cyber_toolkit
```

**Compilation Flags:**
- `-Wall -Wextra`: Enable all warnings
- `-O2`: Optimization level 2
- `-std=c11`: Use C11 standard
- `-I./src`: Include header files from src directory

---

## Usage

### Main Menu

When you run the application, you'll see:

```
╭━━━╮╭╮╱╱╭╮╭━━╮╱╭━━━╮╭━━━╮╭━━━╮╭━━━╮╭━━━╮╭╮╱╭╮╭━━━╮╭━━╮╭━━━━╮╭╮╱╱╭╮╱╱╱╭━━━━╮╭━━━╮╭━━━╮╭╮╱╱╱╭╮╭━╮╭━━╮╭━━━━╮╱╱╱╭━━━╮╭━━━╮╭━━━╮╱╱╱ 
┃╭━╮┃┃╰╮╭╯┃┃╭╮┃╱┃╭━━╯┃╭━╮┃┃╭━╮┃┃╭━━╯┃╭━╮┃┃┃╱┃┃┃╭━╮┃╰┫┣╯┃╭╮╭╮┃┃╰╮╭╯┃╱╱╱┃╭╮╭╮┃┃╭━╮┃┃╭━╮┃┃┃╱╱╱┃┃┃╭╯╰┫┣╯┃╭╮╭╮┃╱╱╱┃╭━╮┃┃╭━╮┃┃╭━╮┃╱╱╱ 
┃┃╱╰╯╰╮╰╯╭╯┃╰╯╰╮┃╰━━╮┃╰━╯┃┃╰━━╮┃╰━━╮┃┃╱╰╯┃┃╱┃┃┃╰━╯┃╱┃┃╱╰╯┃┃╰╯╰╮╰╯╭╯╱╱╱╰╯┃┃╰╯┃┃╱┃┃┃┃╱┃┃┃┃╱╱╱┃╰╯╯╱╱┃┃╱╰╯┃┃╰╯╱╱╱┃╰━╯┃┃╰━╯┃┃┃╱┃┃╱╱╱ 
┃┃╱╭╮╱╰╮╭╯╱┃╭━╮┃┃╭━━╯┃╭╮╭╯╰━━╮┃┃╭━━╯┃┃╱╭╮┃┃╱┃┃┃╭╮╭╯╱┃┃╱╱╱┃┃╱╱╱╰╮╭╯╱╱╱╱╱╱┃┃╱╱┃┃╱┃┃┃┃╱┃┃┃┃╱╭╮┃╭╮┃╱╱┃┃╱╱╱┃┃╱╱╱╱╱┃╭━━╯┃╭╮╭╯┃┃╱┃┃╱╱╱ 
┃╰━╯┃╱╱┃┃╱╱┃╰━╯┃┃╰━━╮┃┃┃╰╮┃╰━╯┃┃╰━━╮┃╰━╯┃┃╰━╯┃┃┃┃╰╮╭┫┣╮╱╱┃┃╱╱╱╱┃┃╱╱╱╱╱╱╱┃┃╱╱┃╰━╯┃┃╰━╯┃┃╰━╯┃┃┃┃╰╮╭┫┣╮╱╱┃┃╱╱╱╱╱┃┃╱╱╱┃┃┃╰╮┃╰━╯┃╱╱╱ 
╰━━━╯╱╱╰╯╱╱╰━━━╯╰━━━╯╰╯╰━╯╰━━━╯╰━━━╯╰━━━╯╰━━━╯╰╯╰━╯╰━━╯╱╱╰╯╱╱╱╱╰╯╱╱╱╱╱╱╱╰╯╱╱╰━━━╯╰━━━╯╰━━━╯╰╯╰━╯╰━━╯╱╱╰╯╱╱╱╱╱╰╯╱╱╱╰╯╰━╯╰━━━╯╱╱╱
          === CYBERSECURITY TOOLKIT PROJECT ===
               Your Security, Our Priority

Main Menu:
1. Register as Normal User
2. Register as Admin
3. Login
4. Exit
```

### User Operations

**Register as Normal User:**
```
- Enter username
- Enter password
- Enter initial balance (optional)
- Account created and logged to users.txt
```

**Login:**
```
- Select user type (Normal User or Admin)
- Enter username
- Enter password
- OTP verification (admins only)
- Access user/admin menu
```

**User Menu Options:**
- View Account Info
- View Transaction History
- Add Balance
- Change Password
- Logout

### Admin Operations

**Admin Menu Options:**
- View All Users
- Update Users (change balance or delete account)
- View Statistics Dashboard
- Logout

**Admin Statistics Include:**
- Total registered users
- Total system balance
- Average user balance

---

## Project Structure

```
simple_cyber_toolkit/
├── Makefile                 # Build configuration
├── README.md               # This file
├── LICENSE                 # MIT License
├── CONTRIBUTING.md         # Contribution guidelines
├── CHANGELOG.md            # Version history
├── .gitignore              # Git ignore rules
├── src/                    # Source code
│   ├── main.c              # Main entry point & UI flow
│   ├── main.h              # Main header (if needed)
│   ├── auth.c              # Authentication (login/register)
│   ├── auth.h              # Auth function declarations
│   ├── user.c              # User operations
│   ├── user.h              # User structure & declarations
│   ├── admin.c             # Admin operations
│   ├── admin.h             # Admin function declarations
│   ├── services.c          # Service utilities
│   ├── services.h          # Service declarations
│   ├── utils.c             # General utilities (colors, helpers)
│   └── utils.h             # Utility declarations
├── build/                  # Compiled binaries (generated)
│   └── cyber_toolkit.exe   # Executable
└── data/                   # Data files (persistent storage)
    ├── users.txt           # User database
    ├── admin.txt           # Admin database
    ├── transaction.txt     # Transaction log
    └── otp/                # OTP directory
        └── admin_otp.txt   # Admin OTP tokens
```

---

## Modules Overview

### `auth.c / auth.h`
Handles user registration and login:
- `registerNormalUser()` - Register standard user accounts
- `registerAdmin()` - Register admin accounts with OTP
- `login()` - Authenticate users (normal or admin)

### `user.c / user.h`
User account operations:
- `userMenu()` - Display user interface
- `checkBalance()` - Verify account funds
- `deductBalance()` - Charge for services
- `addBalance()` - Deposit funds
- `updateBalanceInFile()` - Sync changes to storage
- `viewAccountInfo()` - Display account details
- `viewTransactionHistory()` - Show transaction log
- `changePassword()` - Update user password

### `admin.c / admin.h`
Administrative functions:
- `adminMenu()` - Admin interface
- `viewAllUsers()` - List all user accounts
- `updateUsers()` - Modify user data
- `viewStatsDashboard()` - System statistics

### `services.c / services.h`
- `encryptDecypt()` - Encrypt/Decrypt using Caesar cipher
- `fileIntegrity()` - File Integrity (simple checksum)
- `passwordTool()` - Password Tool (generate/check/suggest)
- `fileShredder()` - Overwrites file with random data before deleting it
- `ipAnalyzer()` - Analyze IP addresses class and type
- `textToHex()` - Converts text to hexadecimal representation
- `numberConverter()` - Converts numbers between binary, decimal and hexadecimal
- `simpleHashGenerator()` -Generates a simple hash for password or text using DJB2 algorithm

### `utils.c / utils.h`
Helper functions:
- Color output (`setColor()`, `resetColor()`)
- General helper functions 
   * `clearScreen()`
   * `getCurrentDateTime(char* buffer, int size)`
   * `logTransaction(const char* username, const char* serviceName, float cost, float balanceAfter)`
   * `generateOTP()`
   * `pressEnterToContinue()`
   * `maskPassword(char* password, int maxLength)`
   * `validatePassword(const char* password)`

---

## Data Files & Security

### File Locations
All data is stored in the `data/` directory:

```
data/
├── users.txt        # Normal user credentials and balances
├── admin.txt        # Admin credentials
├── transaction.txt  # All transaction records
└── otp/
    └── admin_otp.txt # One-Time Passwords for admin verification
```

### File Formats

**users.txt:**
```
username|password|balance
john_doe|mypass123|5000.50
jane_smith|secure456|10000.00
```

**admin.txt:**
```
admin_user|adminpass
root_admin|rootpass123
```

**transaction.txt:**
```
username|Service name|Service cost|Time of using the service|Balance left after
AhmadZain|Encrypt/Decrypt Text|10.00|2026-01-17 14:52:05|70.00
AhmadAli|File Integrity Check|10.00|2026-01-17 15:50:58|80.00
```

### ⚠️ Security Warnings

**DO NOT commit to version control:**
- ❌ Actual user passwords
- ❌ OTP tokens
- ❌ Real account data
- ❌ Sensitive transaction records

Use the [.gitignore](.gitignore) file to prevent accidental commits.

**Production Notes:**
- Implement proper password hashing (bcrypt, argon2)
- Use encrypted storage for sensitive data
- Consider using a proper database (SQLite, PostgreSQL)
- Add SSL/TLS for network transactions (if networking is added)
- Implement proper access controls and audit logging

---

## Sample Output

### Registration Output
```
=== REGISTER AS NORMAL USER ===
Enter your username: alice_wonder
Enter your password: SecurePass123!
Enter initial balance: 5000
User registered successfully!
Data saved to users.txt
```

### Login Output
```
=== LOGIN ===
Select user type:
1. Normal User
2. Admin
Enter choice: 1
Enter username: alice_wonder
Enter password: SecurePass123!
Login successful!
Welcome, alice_wonder!
```

### User Menu
```
=== USER MENU ===
1. View Account Info
2. View Transaction History
3. Add Balance
4. Change Password
5. Logout
Enter choice: 1

--- Account Information ---
Username: alice_wonder
Balance: $5000.00
Account Type: Normal User
```

### Admin Statistics
```
=== SYSTEM STATISTICS DASHBOARD ===
Total Registered Users: 5
Total System Balance: $25,500.50
Average User Balance: $5,100.10
Most Active User: john_doe
```

---

## Testing

### Manual Test Cases

1. **User Registration:**
   ```bash
   make run
   Select: 1 (Register Normal User)
   Enter: username, password, balance
   Verify: user appears in data/users.txt
   ```

2. **Admin Registration:**
   ```bash
   make run
   Select: 2 (Register Admin)
   Enter: username, password
   Verify: admin appears in data/admin.txt and OTP in data/otp/admin_otp.txt
   ```

3. **Login Test:**
   ```bash
   make run
   Select: 3 (Login)
   Enter: registered username and password
   Verify: user menu appears
   ```

4. **Transaction Logging:**
   ```bash
   Login as user → Perform balance deduction
   Verify: transaction recorded in data/transaction.txt
   ```

5. **Admin Features:**
   ```bash
   Login as admin → View all users → Update user balance
   Verify: changes reflected in users.txt and transaction.txt
   ```

### Debugging Build

```bash
# Verbose compilation
gcc -Wall -Wextra -std=c11 -g -I./src src/*.c -o build/cyber_toolkit

# Run with debugger
gdb ./build/cyber_toolkit
```

---

## Code Style

### Simplicity
This project’s explicit goal is simple, readable, well-commented C. Follow these rules:
- **Keep functions short**: ~< 60 lines. If you need nested logic, extract helpers.
- **Avoid complex macros and fancy tricks**: clarity > cleverness.
- **Memory safety**: use fixed-size buffers with clearly defined max lengths and snprintf to avoid overflows.
- **File I/O**: centralize file-read/write logic to helper functions (easier to audit).

### Formatting Rules

- **Indentation**: 4 spaces (no tabs)
- **Line Length**: Maximum 100 characters
- **Naming Conventions**:
  - Functions: `camelCase()` with verbs
  - Variables: `snake_case` for file scope
  - Constants: `UPPER_SNAKE_CASE`
  - Structs: `PascalCase`
- **Comments**: Use `//` for single line, `/* */` for multi-line blocks
- **Header Guards**: `#ifndef MODULE_H`, `#define MODULE_H`, `#endif`

### Example Structure

```c
// File: module.c
#include <stdio.h>
#include "module.h"

// Helper function (file-scoped)
static void helper_function() {
    // implementation
}

// Public function
void publicFunction() {
    // implementation
}
```

---

## Contributing

We welcome contributions! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines on:

- How to report bugs
- How to suggest features
- Coding standards
- Pull request process
- Development setup

### Quick Contribution Steps

1. **Fork the repository**
2. **Create a feature branch**: `git checkout -b feature/your-feature`
3. **Make your changes** following code style guidelines
4. **Test thoroughly** before submitting
5. **Submit a pull request** with clear description

### Common Contributions

- Bug fixes
- Performance improvements
- New user/admin features
- Documentation enhancements
- Cross-platform compatibility

---

## License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

### MIT License Summary
- ✅ Commercial use allowed
- ✅ Modification allowed
- ✅ Distribution allowed
- ✅ Private use allowed
- ⚠️ Include license and copyright notice

---

## Security Notes

### Known Limitations

⚠️ **This is a demonstration project.** For production use:

1. **Password Security**
   - Currently stores plaintext passwords
   - Use bcrypt or Argon2 in production
   
2. **Data Encryption**
   - Files are unencrypted
   - Encrypt sensitive data at rest
   
3. **OTP Implementation**
   - Simple demonstration only
   - Use TOTP/HOTP standards in production
   
4. **Input Validation**
   - Add comprehensive input sanitization
   - Prevent SQL injection and buffer overflows
   
5. **Access Control**
   - Implement proper role-based access control (RBAC)
   - Add audit logging

### Reporting Security Issues

If you discover a security vulnerability:
1. **Do NOT** open a public issue
2. Email details to: az682833@gmail.com
3. Include: description, impact, reproduction steps
4. Allow 48 hours for initial response

---

## Changelog

See [CHANGELOG.md](CHANGELOG.md) for detailed version history and release notes.

### Version History Overview

- **v1.0.0** (2025-01-17) - Initial release
  - Basic user registration and login
  - Admin management features
  - Transaction logging
  - OTP authentication

---

## Author & Acknowledgements

**Author**: Ahmad Zain
**Contact**: az682833@gmail.com

---

## Quick Help

**Having issues?** Try:

1. **Build fails**: Check compiler installation
   ```bash
   gcc --version
   ```

2. **File not found**: Ensure running from project root
   ```bash
   pwd  # Should show: .../simple_cyber_toolkit
   ```

3. **Permission denied (Linux/macOS)**:
   ```bash
   chmod +x build/cyber_toolkit
   ```

4. **Data files missing**: Run the app once to initialize
   ```bash
   make run  # Creates data/ directory automatically
   ```

For more help, see [CONTRIBUTING.md](CONTRIBUTING.md) or open an issue.

---

**Last Updated**: January 17, 2025  
**Status**: Active Development
