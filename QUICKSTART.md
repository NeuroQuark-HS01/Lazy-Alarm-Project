# Quick Start Guide

Get up and running with Lazy Alarm Pro in 5 minutes!

## Installation (Pre-built)

### Windows Users (Easiest)

1. **Download the latest release**
   - Visit: [GitHub Releases](../../releases)
   - Download `LazyAlarmPro-v1.0.exe` or latest version

2. **Run the installer/executable**
   - Double-click the downloaded file
   - Follow on-screen prompts

3. **Grant permissions if prompted**
   - Windows may ask for admin access
   - Click "Yes" to allow

4. **Launch the application**
   - Look for "Lazy Alarm Pro" in Start Menu
   - Or double-click the shortcut on Desktop

## Installation (From Source)

### For Developers

1. **Install Visual Studio**
   - Download: [Visual Studio Community](https://visualstudio.microsoft.com/vs/community/) (Free!)
   - During install, select "Desktop development with C++"

2. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/lazy-alarm-pro.git
   cd lazy-alarm-pro
   ```

3. **Open the project**
   - Open `Lazy Alarm Project.sln` in Visual Studio

4. **Build & Run**
   - Press `Ctrl + Shift + B` to build
   - Press `F5` to run

## First Time Setup

### Your First Alarm

1. **Launch the application**
   - You'll see the main menu

2. **Choose "Add Alarm"**
   - Look for option (usually labeled "1. Add Alarm" or press "A")

3. **Enter alarm time**
   - Format: `HH:MM` (24-hour format)
   - Example: `06:30` for 6:30 AM, `22:00` for 10 PM
   - Press Enter to confirm

4. **Select difficulty level**
   - `1` = Easy (simple notification)
   - `2` = Medium (interactive challenge)
   - `3` = Hardcore (intense wake-up guarantee)
   - Start with Level 1 if unsure

5. **Enable daily repeat (optional)**
   - `y` for yes (repeats every 24 hours)
   - `n` for no (one-time alarm)

6. **Add label (optional)**
   - Example: "Morning Workout", "Study Time"
   - Or press Enter for default

7. **Confirm**
   - Review settings
   - Save alarm

✅ **Your first alarm is now active!**

## First Alarm Triggered

### What to Expect

**Easy Mode (Level 1):**
- Loud beep or system sound
- Console flashes
- Message appears
- Press any key to dismiss

**Medium Mode (Level 2):**
- Intense alarm sound
- Challenge question appears
- Example: "What is 7 + 5?"
- Type your answer and press Enter
- More challenges may follow

**Hardcore Mode (Level 3):**
- Extremely loud alarm
- Multiple challenges required
- Close button is DISABLED (by design!)
- You MUST solve all challenges
- Intensity increases if you answer incorrectly

## Common Operations

### View All Alarms

1. From main menu
2. Select "View Alarms" (usually "2" or "V")
3. See list with:
   - Time
   - Enabled/Disabled status
   - Difficulty level
   - Label

### Turn Off an Alarm (Without Deleting)

1. View all alarms
2. Find the alarm
3. Select "Edit" or "Toggle"
4. Change to "Disabled"
5. Save

### Delete an Alarm

1. View all alarms
2. Select the alarm to delete
3. Choose "Delete" option
4. Confirm deletion

### Edit an Alarm

1. View all alarms
2. Select the alarm
3. Choose "Edit"
4. Change time, difficulty, or label
5. Save changes

## Tips for Success

### For Heavy Sleepers

- 🔥 Use **Hardcore Mode** (Level 3)
- 🔔 Set **multiple backup alarms** 5-10 minutes apart
- 📍 Place phone/speaker **across the room**
- 🎯 Use **daily repeat** for consistent wake-ups

### For Light Sleepers

- ⚡ **Easy Mode** might be sufficient
- 💡 Add a **Medium Mode** alarm as backup
- 📱 Keep nearby for quick response

### Best Practices

1. **Test your alarm** before trusting it for important events
   - Set a test alarm 1 minute away
   - Verify it triggers

2. **Keep the application running**
   - Don't close the window
   - Alarms only work while app is active
   - Minimize to system tray if available

3. **Keep Windows system time accurate**
   - Alarms rely on system clock
   - Sync with internet time

4. **Keep speaker/audio enabled**
   - Check Windows volume (not muted)
   - Verify at least 1 speaker working

## File Locations

The application creates two files in its directory:

**`alarms_pro.txt`**
- Stores all your alarm settings
- Text file, can be edited manually
- Automatically loaded on startup

**`wakeup_history.txt`**
- Records every time an alarm triggers
- Useful for tracking patterns
- Can be cleared if too large

**Find these files:**
- Same folder as `Lazy Alarm Project.exe`
- Usually: `C:\Users\YourName\...\Lazy Alarm Project\`

## Keyboard Shortcuts

| Key | Action |
|-----|--------|
| `A` | Add new alarm |
| `V` | View all alarms |
| `E` | Edit alarm |
| `D` | Delete alarm |
| `T` | Toggle enable/disable |
| `S` | View statistics |
| `H` | View history |
| `Q` | Quit application |
| `ESC` | Cancel/Go back |

## Troubleshooting Quick Fixes

| Problem | Solution |
|---------|----------|
| **Alarm didn't trigger** | Restart app; ensure it's running; check system time |
| **Can't close in Hardcore** | Complete all challenges first (working as designed) |
| **No sound** | Check Windows volume; test speakers |
| **Alarms not saving** | Run as Administrator; check folder permissions |
| **DLL error on startup** | Install [Visual C++ Redistributable](https://support.microsoft.com/en-us/help/2977003) |

**More help?** See [TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md)

## Next Steps

After you're comfortable:

1. **Explore all difficulty levels**
   - Try Level 2 and Level 3
   - Find what works best for you

2. **Read detailed documentation**
   - [FEATURES.md](docs/FEATURES.md) - Comprehensive feature guide
   - [DEVELOPER_GUIDE.md](docs/DEVELOPER_GUIDE.md) - For developers

3. **Contribute!**
   - Found a bug? [Report it](../../issues)
   - Have an idea? [Open a discussion](../../discussions)
   - Want to code? [Check CONTRIBUTING.md](CONTRIBUTING.md)

---

## Need Help?

- 📖 **Documentation:** See [docs/](docs/) folder
- 🐛 **Report a bug:** [GitHub Issues](../../issues)
- 💬 **Ask a question:** [GitHub Discussions](../../discussions)
- 🌟 **Like it?** Star the repository!

---

**Welcome to Lazy Alarm Pro!** ⏰ No more sleepy mornings! 🚀
