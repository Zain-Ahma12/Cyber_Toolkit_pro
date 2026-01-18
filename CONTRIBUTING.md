# Contributing to Cyber Toolkit Pro

First off, thank you for considering contributing to Cyber Toolkit Pro! It's people like you that make this project such a great tool.

## Code of Conduct

This project and everyone participating in it is governed by our Code of Conduct. By participating, you are expected to uphold this code.

### Our Standards

Examples of behavior that contributes to creating a positive environment include:

- Using welcoming and inclusive language
- Being respectful of differing opinions, viewpoints, and experiences
- Gracefully accepting constructive criticism
- Focusing on what is best for the community
- Showing empathy towards other community members

---

## How to Contribute

### Reporting Bugs

Before creating bug reports, please check the issue list as you might find out that you don't need to create one. When you are creating a bug report, please include as many details as possible:

* **Use a clear and descriptive title**
* **Describe the exact steps which reproduce the problem**
* **Provide specific examples to demonstrate the steps**
* **Describe the behavior you observed after following the steps**
* **Explain which behavior you expected to see instead and why**
* **Include screenshots and animated GIFs if possible**
* **Include your environment details** (OS, compiler, C version, etc.)

### Suggesting Enhancements

Enhancement suggestions are tracked as GitHub issues. When creating an enhancement suggestion, please include:

* **Use a clear and descriptive title**
* **Provide a step-by-step description of the suggested enhancement**
* **Provide specific examples to demonstrate the steps**
* **Describe the current behavior and expected behavior**
* **Explain why this enhancement would be useful**

### Pull Requests

* Fill in the required template
* Follow the C styleguide (see below)
* End all files with a newline
* Avoid platform-dependent code
* Document new code with comments
* Write meaningful commit messages

---

## Styleguides

### C Code Style

All C code must follow these conventions:

#### Naming Conventions

```c
// Functions: camelCase with verbs
void registerUser();
int checkBalance();

// Variables: camelCase
int userCount;
float accountBalance;
char userName[50];

// Constants: UPPER_SNAKE_CASE
#define MAX_USERNAME_LENGTH 50
#define DEFAULT_BALANCE 1000.00

// Structs: PascalCase
typedef struct {
    char name[50];
    int age;
} User;

// File scope functions: static
static void helperFunction();
```

#### Formatting

```c
// Indentation: 4 spaces (not tabs)
void function() {
    if (condition) {
        printf("Hello\n");
    }
}

// Line length: Maximum 100 characters
// Long lines should be broken:
result = longFunctionName(param1, param2,
                         param3, param4);

// Spaces around operators
int sum = a + b;
int product = a * b;

// No space after cast
int value = (int)floatValue;

// Comments
// Single line comments start with //

/* Multi-line comments
   span multiple lines
   and are indented properly */
```

#### Header Files

```c
// Always use header guards
#ifndef MODULE_H
#define MODULE_H

// Include necessary headers
#include <stdio.h>
#include "other_module.h"

// Function declarations with comments
/**
 * Registers a new user account
 * @param username The username (max 50 chars)
 * @param password The password (max 50 chars)
 * @return 1 if successful, 0 otherwise
 */
int registerUser(const char *username, const char *password);

#endif // MODULE_H
```

### Commit Messages

* Use the present tense ("Add feature" not "Added feature")
* Use the imperative mood ("Move cursor to..." not "Moves cursor to...")
* Limit the first line to 72 characters or less
* Reference issues and pull requests liberally after the first line

Example:
```
Add user balance validation

- Implement balance check before service deduction
- Add error messages for insufficient funds
- Update transaction logging for failed transactions

Fixes #42
```

### Documentation

* Update README.md with any new features
* Add comments to complex functions
* Document data file formats if changed
* Update CHANGELOG.md for version releases

---

## Development Setup

### Prerequisites

- GCC compiler (MinGW on Windows)
- GNU Make
- Git
- Text editor or IDE (VS Code recommended)

### Setup Steps

1. **Fork and clone the repository**
   ```bash
   git clone [https://github.com/your-username/simple_cyber_toolkit.git](https://github.com/Zain-Ahma12/Cyber_Toolkit_pro)
   cd simple_cyber_toolkit
   ```

2. **Build the project**
   ```bash
   make clean
   make
   ```

3. **Create a feature branch**
   ```bash
   git checkout -b feature/amazing-feature
   ```

4. **Make your changes** and test thoroughly

5. **Commit your changes**
   ```bash
   git add .
   git commit -m "Add amazing feature"
   ```

6. **Push to your fork**
   ```bash
   git push origin feature/amazing-feature
   ```

7. **Open a Pull Request**

---

## Testing

### Before Submitting a Pull Request

- [ ] Code builds without errors: `make clean && make`
- [ ] No compiler warnings with `-Wall -Wextra`
- [ ] Manual testing completed
- [ ] Changes don't break existing functionality
- [ ] Code follows style guidelines
- [ ] Comments added for complex logic
- [ ] Documentation updated if needed

### Test Checklist for New Features

- [ ] Feature works as designed
- [ ] Edge cases are handled
- [ ] Error messages are clear
- [ ] Data persistence works correctly
- [ ] No memory leaks (test with valgrind if possible)

---

## Types of Contributions

### Code Contributions
- Bug fixes
- New features
- Performance improvements
- Code refactoring

### Documentation Contributions
- README improvements
- Code comments
- API documentation
- Usage examples

### Testing Contributions
- Bug reports with test cases
- Test coverage improvements
- Platform compatibility testing

---

## Project Structure Reference

```
simple_cyber_toolkit/
├── src/           # Source files
├── build/         # Compiled binaries (gitignored)
├── data/          # Data files (gitignored)
├── Makefile       # Build configuration
├── README.md      # Project documentation
├── LICENSE        # MIT License
├── CHANGELOG.md   # Version history
└── CONTRIBUTING.md # This file
```

---

## Additional Notes

### Creating Issues

When creating an issue, include:
- Clear title and description
- Reproduction steps for bugs
- Expected vs actual behavior
- Environment information
- Screenshots/logs if applicable

### Discussion

- Use GitHub Issues for bugs and features
- Be respectful and constructive
- Avoid duplicate issues
- Search before creating new issues

---

## License

By contributing to Cyber Toolkit Pro, you agree that your contributions will be licensed under its MIT License.

---

## Questions?

Feel free to:
- Open a GitHub Discussion
- Open an Issue with your question
- Check existing documentation

Thank you for contributing to Cyber Toolkit Pro! 🎉
