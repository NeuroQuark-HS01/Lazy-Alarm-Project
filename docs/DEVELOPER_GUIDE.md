# Developer Guide

This guide is for developers who want to understand, modify, or contribute to the Lazy Alarm Pro codebase.

## Project Architecture

### High-Level Overview

```
┌─────────────────────────────────────────────────────┐
│          Main Application (lazy_alarm.cpp)          │
├─────────────────────────────────────────────────────┤
│                                                     │
│  ┌──────────────────────────────────────────────┐  │
│  │      Console UI & Input Handling             │  │
│  │  - Menu display                              │  │
│  │  - User input processing                     │  │
│  └──────────────────────────────────────────────┘  │
│                        ↓                             │
│  ┌──────────────────────────────────────────────┐  │
│  │      Alarm Management Layer                  │  │
│  │  - Create/Edit/Delete alarms                │  │
│  │  - Load/Save from disk                      │  │
│  │  - Alarm structure: time, difficulty, etc.  │  │
│  └──────────────────────────────────────────────┘  │
│                        ↓                             │
│  ┌──────────────────────────────────────────────┐  │
│  │      Alarm Monitoring Engine                 │  │
│  │  - Background thread monitoring              │  │
│  │  - Time comparison & triggering              │  │
│  │  - Thread-safe atomic operations             │  │
│  └──────────────────────────────────────────────┘  │
│                        ↓                             │
│  ┌──────────────────────────────────────────────┐  │
│  │      Challenge System                        │  │
│  │  - Difficulty 1: Simple notification         │  │
│  │  - Difficulty 2: Interactive challenges      │  │
│  │  - Difficulty 3: Hardcore mode               │  │
│  │  - Anti-cheat mechanisms                     │  │
│  └──────────────────────────────────────────────┘  │
│                        ↓                             │
│  ┌──────────────────────────────────────────────┐  │
│  │      Data Persistence                        │  │
│  │  - alarms_pro.txt (settings)                │  │
│  │  - wakeup_history.txt (logs)                │  │
│  └──────────────────────────────────────────────┘  │
│                                                     │
└─────────────────────────────────────────────────────┘
```

## Code Structure

### Main Components

#### 1. Data Structures

```cpp
struct Alarm {
	int hour = -1;              // 0-23
	int minute = -1;            // 0-59
	bool enabled = false;       // Active status
	bool repeatDaily = false;   // Recurrence flag
	int difficulty = 1;         // 1=Easy, 2=Medium, 3=Hardcore
	string label = "Alarm";     // User-defined name
};
```

**Array of Alarms:**
```cpp
Alarm alarms[MAX_ALARMS];  // MAX_ALARMS = 5
```

#### 2. Global State Management

```cpp
mt19937 rng(random_device{}());    // Random number generator
atomic<bool> isRinging(false);     // Thread-safe alarm state
atomic<int> alarmIntensity(1);     // Current intensity level
```

**Thread Safety Notes:**
- Uses C++11 `std::atomic<>` for safe concurrent access
- Prevents race conditions during alarm triggers
- Multiple threads can read/modify intensity safely

### Key Functions

#### Console & UI Functions

```cpp
// Set console text color (Windows API)
void setConsoleColor(int color)

// Prevent user from closing window (Hardcore mode)
void setCloseButtonEnabled(bool enable)

// Display colorized menu
void displayMenu()

// Get user input with validation
int getUserChoice()
```

#### Alarm Management Functions

```cpp
// Core alarm operations
void addAlarm()
void editAlarm()
void deleteAlarm()
void displayAllAlarms()
void enableDisableAlarm()

// File I/O
void loadAlarmsFromFile()
void saveAlarmsToFile()
void logToHistory(const Alarm& alarm, const string& status)

// Time comparison
bool isTimeForAlarm(const Alarm& alarm, int currentHour, int currentMinute)
```

#### Challenge System Functions

```cpp
// Difficulty-specific handlers
void handleEasyMode(const Alarm& alarm)      // Level 1
void handleMediumMode(const Alarm& alarm)    // Level 2
void handleHardcoreMode(const Alarm& alarm)  // Level 3

// Challenge generation
int generateRandomChallenge()
bool validateChallenge(int answer)

// Anti-cheat
void disableCloseButton()
void enableCloseButton()
```

#### Background Monitoring

```cpp
// Main loop running in background thread
void alarmMonitoringThread()

// Check all alarms and trigger if needed
void checkAndTriggerAlarms()
```

## Development Workflow

### Setting Up Development Environment

1. **Clone the repository:**
   ```bash
   git clone https://github.com/yourusername/lazy-alarm-pro.git
   ```

2. **Open in Visual Studio:**
   - File → Open → Project/Solution
   - Select `Lazy Alarm Project.sln`

3. **Configure Debug Settings:**
   - Project → Properties → Debugging
   - Set Working Directory to project folder
   - Ensures `alarms_pro.txt` is found

4. **Build:**
   - `Ctrl + Shift + B` to build
   - `F5` to start debugging

### Code Style Guidelines

**Naming:**
```cpp
// Good
void triggerAlarmChallenge(const Alarm& alarm)
int calculateTimeUntilAlarm()
string formatAlarmTime(int hour, int minute)

// Avoid
void trigger_alarm()
void foo(Alarm a)
string fmt()
```

**Formatting:**
- 4-space indentation (not tabs)
- K&R brace style
- Max 100 characters per line
- One blank line between functions

**Comments:**
```cpp
// Use comments for WHY, not WHAT
// Good
int delay = calculateTimeUntilAlarm();
// Add extra 100ms to account for system clock precision

// Avoid
int delay = time2 - time1;  // Calculate delay
```

## Common Development Tasks

### Adding a New Alarm Difficulty Level

1. **Define new level** in constants:
   ```cpp
   const int DIFFICULTY_EXTREME = 4;
   ```

2. **Update Alarm struct** if needed:
   ```cpp
   // Add fields to track mode-specific data
   int challengesCompleted = 0;
   ```

3. **Create handler function:**
   ```cpp
   void handleExtremeMode(const Alarm& alarm) {
	   // Implementation
   }
   ```

4. **Update trigger logic:**
   ```cpp
   switch (currentAlarm.difficulty) {
	   case 1: handleEasyMode(currentAlarm); break;
	   case 2: handleMediumMode(currentAlarm); break;
	   case 3: handleHardcoreMode(currentAlarm); break;
	   case 4: handleExtremeMode(currentAlarm); break;  // NEW
   }
   ```

5. **Update documentation:**
   - Add to `docs/FEATURES.md`
   - Update README.md if relevant

### Modifying Persistence (File I/O)

**Current file format** (alarms_pro.txt):
```
HH:MM enabled repeatDaily difficulty label
06:30 1 1 2 Morning Workout
22:00 0 0 1 Evening Reminder
```

**To change format:**

1. Update `loadAlarmsFromFile()`:
   ```cpp
   void loadAlarmsFromFile() {
	   ifstream file(ALARMS_FILE);
	   // Parse with new format
   }
   ```

2. Update `saveAlarmsToFile()`:
   ```cpp
   void saveAlarmsToFile() {
	   ofstream file(ALARMS_FILE);
	   // Write with new format
   }
   ```

3. **Migration consideration:**
   - Add version field to file format
   - Implement backwards compatibility if needed

### Adding New Console Colors

```cpp
// Windows color codes
#define FOREGROUND_BLACK        0
#define FOREGROUND_BLUE         1
#define FOREGROUND_GREEN        2
#define FOREGROUND_CYAN         3
#define FOREGROUND_RED          4
#define FOREGROUND_MAGENTA      5
#define FOREGROUND_YELLOW       6
#define FOREGROUND_WHITE        7
#define BACKGROUND_* BIT_SHIFT  (multiply by 16)

// Usage
setConsoleColor(FOREGROUND_GREEN | BACKGROUND_BLACK);
cout << "Important message" << endl;
setConsoleColor(7);  // Reset to white
```

## Threading Model

### Background Monitoring Thread

The application uses a background thread to monitor alarms:

```cpp
// In main loop
thread monitoringThread(alarmMonitoringThread);
monitoringThread.detach();  // Run independently

// In thread function
void alarmMonitoringThread() {
	while (true) {
		checkAndTriggerAlarms();
		this_thread::sleep_for(chrono::seconds(1));
	}
}
```

**Key Points:**
- Thread checks every 1 second
- Uses atomic variables for safe state sharing
- Main thread handles UI, background handles alarms
- No mutex needed (atomic operations are sufficient)

### Thread Safety Considerations

```cpp
// SAFE: Using atomic<>
atomic<bool> isRinging(false);
isRinging = true;  // Thread-safe

// UNSAFE: Raw bool
bool isRinging = false;
isRinging = true;  // NOT thread-safe (can be interrupted)
```

## Testing Your Changes

### Manual Testing Checklist

- [ ] Alarms are saved and loaded correctly
- [ ] Alarms trigger at exact specified time
- [ ] Difficulty levels work as designed
- [ ] Daily repeat activates correctly
- [ ] History file is created and updated
- [ ] No crashes on edge cases (time 00:00, 23:59, etc.)
- [ ] Difficulty changes persist after restart
- [ ] Maximum alarm count (5) is enforced
- [ ] Application runs smoothly for 1 hour continuous use

### Edge Cases to Test

```cpp
// Test time boundaries
Alarm midnight; midnight.hour = 0; midnight.minute = 0;      // 00:00
Alarm endOfDay; endOfDay.hour = 23; endOfDay.minute = 59;    // 23:59

// Test array limits
// Try to add 6th alarm (should fail gracefully)

// Test file corruption
// Delete alarms_pro.txt while app is running
// App should handle or recreate

// Test challenge failure
// Give wrong answers repeatedly in Hardcore mode
// Should increase intensity
```

## Performance Considerations

### Optimization Tips

1. **Time checks are fast:**
   - Integer comparison: ~1 nanosecond
   - 5 alarms checked every second: negligible impact

2. **File I/O is expensive:**
   - Only save when needed (not every loop)
   - Batch operations when modifying multiple alarms

3. **Console operations:**
   - `setConsoleColor()` is relatively slow
   - Cache colors when possible
   - Avoid changing color too frequently

### Profiling

To measure performance:

```cpp
#include <chrono>
using namespace std::chrono;

auto start = high_resolution_clock::now();
checkAndTriggerAlarms();
auto end = high_resolution_clock::now();
auto duration = duration_cast<milliseconds>(end - start);
cout << "Execution time: " << duration.count() << "ms" << endl;
```

## Debugging Tips

### Using Visual Studio Debugger

```cpp
// Set breakpoint: F9
// Step over: F10
// Step into: F11
// Continue: F5
// Watch variables: Ctrl+Alt+W

// In debug console:
// View variable: ?variableName
// Evaluate expression: ?hour > 6 && hour < 22
```

### Common Breakpoints

```cpp
void checkAndTriggerAlarms() {  // F9 here to track triggers
	// ...
}

void handleHardcoreMode(const Alarm& alarm) {  // F9 to debug challenges
	// ...
}

void saveAlarmsToFile() {  // F9 to debug file I/O
	// ...
}
```

### Debug Output

```cpp
// In code
cout << "[DEBUG] Alarm trigger check: " << hour << ":" << minute << endl;
cerr << "[ERROR] File not found: " << ALARMS_FILE << endl;

// Use in conditional breakpoints
// Set breakpoint, Right-click → Filter → "condition"
// hour == 6 && minute == 30
```

## Compilation & Linking

### Prerequisites

- Visual Studio 2015 or later
- Windows SDK
- C++11 or later standard

### Compiler Flags

The `.vcxproj` file should include:

```xml
<LanguageStandard>stdcpplatest</LanguageStandard>
<PreprocessorDefinitions>NOMINMAX;%(PreprocessorDefinitions)</PreprocessorDefinitions>
```

**Why NOMINMAX?**
- Windows.h defines `min()` and `max()` macros
- Conflicts with `std::min` and `std::max`
- `NOMINMAX` prevents macro definition

## Extending the Project

### Adding Database Support

Currently uses flat files. To add SQLite:

1. Add SQLite dependency
2. Create new `DatabaseManager` class
3. Refactor file I/O functions
4. Update build configuration

### Adding GUI (from Console)

Consider migration path:
- Keep core logic (Alarm struct, challenge system)
- Create new UI layer (WinForms or Qt)
- Share business logic between UI and console

### Cross-Platform Support

For Linux/Mac:
- Replace Windows API calls with platform-agnostic alternatives
- Use `#ifdef _WIN32` for platform-specific code
- Test on target platforms

## Useful Resources

- [C++ Reference](https://en.cppreference.com/)
- [Windows API Documentation](https://docs.microsoft.com/en-us/windows/win32/)
- [Visual Studio Debugging Guide](https://docs.microsoft.com/en-us/visualstudio/debugger/)
- [Git Workflow](https://github.com/firstcontributions/first-contributions)

## Contributing

1. Follow the [CONTRIBUTING.md](../CONTRIBUTING.md) guidelines
2. Test thoroughly before submitting PR
3. Update documentation for new features
4. Include commit messages describing changes
5. Be open to feedback during review

---

Happy coding! If you have questions, open an issue on GitHub! 🚀
