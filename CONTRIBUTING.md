# Contributing to Lazy Alarm Pro

First off, thank you for considering contributing to Lazy Alarm Pro! It's people like you that make this project such a great tool. We welcome contributions from the community - whether it's bug fixes, feature requests, documentation improvements, or entirely new features.

## Code of Conduct

This project and everyone participating in it is governed by our [Code of Conduct](CODE_OF_CONDUCT.md). By participating, you are expected to uphold this code.

## How Can I Contribute?

### Reporting Bugs

Before creating bug reports, please check the issue list as you might find out that you don't need to create one. When you are creating a bug report, please include as many details as possible:

* **Use a clear, descriptive title**
* **Describe the exact steps which reproduce the problem**
* **Provide specific examples to demonstrate the steps**
* **Describe the behavior you observed after following the steps**
* **Explain which behavior you expected to see instead and why**
* **Include screenshots and animated GIFs if possible**
* **Include your environment:** Windows version, Visual Studio version, etc.

### Suggesting Enhancements

Enhancement suggestions are tracked as GitHub issues. Create an issue on the repository with the following information:

* **Use a clear, descriptive title**
* **Provide a step-by-step description of the suggested enhancement**
* **Provide specific examples to demonstrate the steps**
* **Describe the current behavior** and **the expected behavior**
* **Explain why this enhancement would be useful**

### Pull Requests

* Follow the [C++ Style Guide](#c-style-guide)
* Include appropriate test cases
* End all files with a newline
* Avoid platform-specific code when possible
* Write clear commit messages (see below)

## Development Setup

1. **Fork and Clone**
   ```bash
   git clone https://github.com/yourusername/lazy-alarm-pro.git
   cd lazy-alarm-pro
   ```

2. **Create a Branch**
   ```bash
   git checkout -b feature/your-feature-name
   ```

3. **Install Dependencies**
   - Visual Studio 2015 or later with C++ development tools
   - Windows SDK

4. **Build the Project**
   - Open `Lazy Alarm Project.sln` in Visual Studio
   - Press `Ctrl + Shift + B` to build

## C++ Style Guide

### Naming Conventions

* **Classes and Structs:** PascalCase (e.g., `AlarmManager`, `UserSettings`)
* **Functions and Methods:** camelCase (e.g., `setAlarm()`, `dismissCurrentAlarm()`)
* **Variables:** camelCase (e.g., `currentTime`, `isAlarmActive`)
* **Constants:** UPPER_SNAKE_CASE (e.g., `MAX_ALARMS`, `DEFAULT_TIMEOUT`)
* **Private Members:** prefix with underscore (e.g., `_internalBuffer`)

### Code Formatting

* **Indentation:** 4 spaces (not tabs)
* **Line Length:** Keep lines under 100 characters when possible
* **Braces:** Opening braces on the same line (K&R style)

```cpp
void exampleFunction() {
	if (condition) {
		// code here
	} else {
		// code here
	}
}
```

### Comments

* Write self-documenting code first
* Use comments to explain the "why", not the "what"
* Use `//` for single-line comments
* Use `/* */` for multi-line comments

```cpp
// Good
int calculateAlarmDelay(int targetHour, int targetMinute) {
	// Returns delay in milliseconds until alarm should trigger
	// Accounts for timezone offsets
}

// Avoid
int x = 3600000; // This is milliseconds in an hour
```

### Best Practices

* Use standard library containers (`vector`, `map`, etc.) instead of raw arrays when appropriate
* Use `std::chrono` for time-related operations
* Use `nullptr` instead of `NULL`
* Prefer `const` correctness
* Use `std::string` instead of C-style strings
* Avoid global variables; use classes/structs instead

## Commit Messages

Use clear and descriptive commit messages:

```bash
# Good
git commit -m "Add: Implement snooze functionality for all difficulty levels"
git commit -m "Fix: Resolve segmentation fault in alarm timer thread"
git commit -m "Docs: Update installation instructions for Windows 11"

# Avoid
git commit -m "fixed stuff"
git commit -m "asdf"
git commit -m "WIP"
```

### Commit Message Format

```
<type>: <subject>

<body>

<footer>
```

**Types:**
* `Add:` for new features
* `Fix:` for bug fixes
* `Docs:` for documentation changes
* `Style:` for formatting/style changes
* `Refactor:` for code reorganization
* `Perf:` for performance improvements
* `Test:` for test additions/modifications

## Testing

* Test your changes thoroughly before submitting a PR
* Verify on Windows (target platform)
* Test both Debug and Release builds
* Provide clear steps for manual testing if automated tests aren't applicable

## Documentation

* Update README.md if you change functionality
* Add comments to complex code sections
* Update docs/ folder for significant features
* Use clear, professional language

## Review Process

1. **Automated Checks:** GitHub will run checks on your PR
2. **Code Review:** Maintainers will review your changes
3. **Feedback:** Address any requested changes
4. **Merge:** Once approved, your PR will be merged!

## Questions?

Feel free to open an issue with the `question` label or start a discussion. The community is here to help!

## Recognition

Contributors will be:
* Listed in the README.md
* Mentioned in release notes for their contributions
* Credited in the commit history

Thank you for contributing to Lazy Alarm Pro! 🚀
