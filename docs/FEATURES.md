# Lazy Alarm Pro - Features Guide

## Overview

This document provides a comprehensive overview of all features available in Lazy Alarm Pro Desktop Edition.

## Alarm Management

### Creating Alarms

**Steps:**
1. Launch the application
2. Select "Add Alarm" or press `A`
3. Enter the time in 24-hour format (HH:MM)
4. Choose difficulty level (1-3)
5. Optionally enable daily repeat
6. Add a custom label
7. Confirm and save

**Supported Time Format:**
- Hours: 00-23
- Minutes: 00-59
- Example: 06:30 (6:30 AM), 18:45 (6:45 PM)

### Alarm Storage

Alarms are automatically saved to `alarms_pro.txt` with the following information:
- Alarm time (HH:MM)
- Enabled/Disabled status
- Difficulty level
- Daily repeat setting
- Custom label

Maximum alarms: **5 simultaneous alarms**

### Editing & Deleting

- **Edit:** Modify any alarm's time, difficulty, or label
- **Delete:** Permanently remove an alarm
- **Enable/Disable:** Toggle alarm without deletion

Changes are automatically saved to disk.

## Difficulty Levels

### Level 1: Easy Mode

**Characteristics:**
- 🔔 Simple notification-based alarm
- Clear console message
- Quick dismissal (press any key)
- Best for: Light sleepers, general reminders
- Intensity: 1/10

**When alarm triggers:**
- Loud beep or system sound
- Console flashes
- Display message appears
- Press any key to dismiss

### Level 2: Medium Mode

**Characteristics:**
- 🎮 Interactive challenge required
- Increasing alarm intensity
- Must engage to dismiss
- Best for: Regular sleepers, actual wake-ups needed
- Intensity: 5/10

**Interactive Elements:**
- Random challenge questions
- Math problems to solve
- Timed responses
- Consecutive correct answers required

**Example Challenges:**
```
Quick on your feet?
Answer: 7 + 8 = ?
(Incorrect attempts increase alarm intensity)
```

### Level 3: Hardcore Mode

**Characteristics:**
- 🔥 Extreme anti-procrastination mode
- Maximum alarm intensity
- Complex challenges required
- Persistent triggers
- Close button disabled
- Best for: Heavy sleepers, ultimate wake-up guarantee
- Intensity: 10/10

**Advanced Features:**
- Progressively harder challenges
- Multiple successful answers required
- Increasing alarm volume/frequency
- System tray lockout attempts
- Cannot close window until challenge is complete
- Background process may require force-kill (by design!)

**Hardcore Mode Challenges:**
```
You WILL wake up!

Round 1: 15 + 27 = ?
Round 2: Solve: (8 * 6) + 3 = ?
Round 3: What year is it? (verify typing accuracy)
```

**Warning:** Hardcore mode is intentionally aggressive and difficult to disable. This is a feature, not a bug!

## History Tracking

### Wake-up History

The application logs every alarm trigger to `wakeup_history.txt`:

**Logged Information:**
- Date and time alarm was triggered
- Alarm label (if set)
- Difficulty level used
- Challenge completion time (for levels 2-3)
- System time when dismissed

**Example History Entry:**
```
[2024-01-15 06:30:00] Alarm: "Morning Workout" - Level 2 - Dismissed at 06:35:22
[2024-01-15 22:00:00] Alarm: "Study Time" - Level 1 - Dismissed at 22:00:05
```

### Using History Data

- Track your wake-up patterns
- Analyze snooze times
- Identify best alarm times
- Monitor difficulty effectiveness
- Share with accountability partners

## Daily Repeat Feature

### Setting Up Daily Alarms

1. Create a new alarm
2. Set the time
3. When prompted, enable "Repeat Daily"
4. Save

### Behavior

- ✅ Repeats every 24 hours
- ✅ Maintains same difficulty level
- ✅ Keeps custom label
- ✅ Survives application restart
- ✅ Continues until manually disabled

### Examples

- **6:30 AM - Workout:** Repeats every morning
- **9:00 PM - Study Reminder:** Repeats every evening
- **12:00 PM - Lunch Break:** Repeats at noon daily

## Custom Labels

### Why Use Labels?

Labels help you organize and identify alarms quickly:
- "Morning Workout"
- "Study Session"
- "Medication Reminder"
- "Project Deadline Alert"
- "Gym Day"

### Setting Labels

When creating an alarm:
```
Enter alarm label (default: "Alarm"): Morning Run
```

Labels are:
- Max 30 characters
- Displayed in alarm list
- Recorded in history
- Useful for tracking purposes

## Anti-Cheat Features (Hardcore Mode)

### Why Anti-Cheat?

Lazy Alarm Pro includes anti-cheat systems to ensure you actually complete the alarm challenge:

### Anti-Cheat Mechanisms

1. **Close Button Disabled:** Cannot close the window
2. **Process Lock:** Application ignores force-close attempts initially
3. **Screen Lock:** Area around alarm is locked
4. **Alt+F4 Prevention:** Keyboard shortcuts blocked
5. **Challenge Verification:** Answers validated in real-time

### Legitimate Exit

The only way to dismiss the alarm in Hardcore mode is:
- ✅ Solve all challenges correctly
- ✅ Complete the wake-up verification
- ✅ Success message appears

### Force Exit (Last Resort)

If the application becomes unresponsive:
1. Open Task Manager (Ctrl + Shift + Esc)
2. Find "Lazy Alarm Project" process
3. Click "End Task"

**Note:** This triggers a "failure" log in history

## Thread Safety & Performance

### Technical Highlights

- **Multi-threaded alarm monitoring** using C++11 `<thread>`
- **Atomic operations** for safe state management
- **Real-time intensity tracking** using `std::atomic`
- **Non-blocking alarm checks** running in background
- **Low CPU usage:** ~1-2% idle, ~5-10% when triggered

### Performance Tips

- Up to 5 alarms can run simultaneously
- Each alarm has its own verification thread
- No lag or UI freezing
- Lightweight system resource usage

## Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| `A` | Add new alarm |
| `V` | View all alarms |
| `E` | Edit alarm |
| `D` | Delete alarm |
| `T` | Toggle alarm enabled/disabled |
| `S` | View statistics |
| `H` | View wake-up history |
| `Q` | Quit application |
| `ESC` | Cancel current operation |

## Tips & Tricks

### For Heavy Sleepers

1. Use **Hardcore Mode** for guaranteed wake-ups
2. Set a **main alarm** at target time
3. Add a **backup alarm** 5 minutes earlier (Medium mode)
4. Place phone/speaker **across the room**
5. Review **history** to find optimal difficulty

### For Productivity

1. Use **custom labels** to categorize alarms
2. Track completion time in **history**
3. Gradually **increase difficulty** as you adapt
4. Set **repetitive daily alarms** for routines
5. Use **multiple difficulty alarms** as backup layers

### Technical Optimization

1. **Don't set all 5 alarms** at the exact same time (slight stagger helps)
2. **Close unnecessary programs** before Hardcore challenges
3. **Keep application in focus** for best responsiveness
4. **Disable screen savers** so alarms aren't obscured
5. **Keep Windows updated** for compatibility

## Troubleshooting

### Common Issues & Solutions

**Q: "Alarm didn't trigger at the right time"**
- A: Ensure Windows system time is correct
- Verify alarm is enabled (check the list)
- Try restarting the application

**Q: "Can't close the window in Hardcore mode"**
- A: This is intentional! Solve all challenges first
- Last resort: Use Task Manager to end process

**Q: "Challenges are too easy/hard"**
- A: Difficulty is by design; you'll adapt
- Try different difficulty levels for different alarms
- Use Medium mode if Hardcore is too intense

**Q: "Alarms aren't saving"**
- A: Ensure write permissions in app directory
- Try running as Administrator
- Check if disk space is available

## Future Features

Planned enhancements:
- 🌙 Smart wake-up time prediction
- 🔊 Custom alarm sounds library
- 🌐 Multi-language support
- 📱 Mobile companion app
- 📊 Analytics dashboard
- 🎵 Integration with music streaming services

---

For more help, please open an issue on GitHub!
