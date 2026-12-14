# Troubleshooting Guide

## Installation & Setup Issues

### Issue: "VCRUNTIME140.dll not found" or similar DLL errors

**Cause:** Visual C++ Runtime is not installed on your system

**Solutions:**
1. **Download Visual C++ Redistributable:**
   - Visit: https://support.microsoft.com/en-us/help/2977003
   - Download the latest Visual C++ Redistributable for Visual Studio
   - Choose x64 version for 64-bit Windows
   - Install and restart your computer

2. **Alternative - Rebuild the project:**
   - If you have Visual Studio installed, rebuild the project
   - This will link against your local runtime installation

---

## Build Issues

### Issue: "Cannot find required build tools"

**Symptoms:**
- "RC1015: cannot find rc.exe"
- Missing platform toolset errors

**Solution:**
1. Open Visual Studio Installer
2. Click "Modify" on your Visual Studio installation
3. Go to "Individual Components"
4. Ensure the following are checked:
   - Windows 10/11 SDK
   - MSVC v143 C++ compiler (or your version)
   - C++ build tools
5. Click "Modify" and wait for installation
6. Restart Visual Studio and rebuild

### Issue: Compilation errors with `#include <windows.h>`

**Symptoms:**
```
error: 'max' is not a member of 'std'
error: 'min' is not a member of 'std'
```

**Cause:** Windows.h macros conflict with std namespace

**Solution:**
- The project already includes `#define NOMINMAX` at the top
- If you still get errors, ensure it's the FIRST line of lazy_alarm.cpp
- Rebuild the solution (Clean + Build)

### Issue: Character encoding problems

**Symptoms:**
- Special characters display as gibberish
- Console output is garbled

**Solution:**
1. Right-click on project → Properties
2. Go to: Configuration Properties → General
3. Set "Character Set" to: "Use Unicode Character Set" or "Multi-Byte Character Set"
4. Click OK and rebuild

---

## Runtime Issues

### Issue: Alarm doesn't trigger at the specified time

**Troubleshooting steps:**

1. **Check system time:**
   - Windows clock must be accurate for alarms to trigger
   - Open Settings → Time & language → Check date/time
   - If wrong, click "Set time automatically"

2. **Verify alarm is enabled:**
   - Launch the application
   - View all alarms (usually "V" or menu option)
   - Ensure your alarm shows as "ENABLED"
   - If disabled, edit and enable it

3. **Check if application is running:**
   - Alarms only trigger while the application is running
   - Don't close the window; minimize to system tray instead (if supported)

4. **Restart the application:**
   - Close completely and reopen
   - Re-verify the alarm exists and is enabled

5. **Review wake-up history:**
   - Open `wakeup_history.txt` to see if alarm triggered but you missed it
   - Check timestamps

### Issue: "Cannot close the application window" (Hardcore Mode)

**This is intentional behavior**, but here's what to do:

1. **During alarm (Expected):**
   - You MUST complete all challenges
   - Re-read the challenge and answer correctly
   - Multi-round challenges require all correct answers
   - Only after all rounds pass will you see dismissal option

2. **Normal operation (Unexpected):**
   - If the close button is disabled when NO alarm is active, restart
   - Use Task Manager: `Ctrl + Shift + Esc` → Find process → End Task

3. **Last resort:**
   - Open Task Manager
   - Find "Lazy Alarm Project"
   - Click "End Task"
   - Consider filing a bug report on GitHub

### Issue: "File not found" or "Cannot read alarms"

**Symptoms:**
- Application won't load saved alarms
- Error message on startup

**Solution:**
1. **Check permissions:**
   - Right-click application → "Run as Administrator"
   - Ensure write permissions for the directory

2. **Verify file locations:**
   - `alarms_pro.txt` - stores alarm settings
   - `wakeup_history.txt` - stores history
   - Both should be in the same folder as the .exe

3. **If files are corrupted:**
   - Delete both `.txt` files
   - Restart the application (it will create fresh ones)
   - Re-add your alarms

---

## Performance Issues

### Issue: High CPU usage during idle

**Normal behavior:**
- Idle CPU usage should be 0-2%
- When alarm is active: 5-10%

**If CPU is higher:**
1. **Close other programs** that might interfere
2. **Disable visual effects:**
   - Windows Settings → System → Display → Advanced display settings
   - Adjust visual effects for better performance
3. **Check for malware:**
   - Run Windows Defender full scan
4. **Report the issue:**
   - Create a GitHub issue with system specs

### Issue: Long challenge response time / lag

**Symptoms:**
- Challenges take several seconds to respond
- Keyboard input feels delayed

**Solutions:**
1. **Close background applications**
   - Open Task Manager
   - Close unnecessary programs
   - Try again

2. **Restart the application**
   - Close completely and reopen
   - Alarms remain saved

3. **Update Windows**
   - Settings → Update & Security → Check for updates
   - Restart after updating

---

## Audio Issues

### Issue: No sound coming from alarm

**Troubleshooting:**

1. **Check Windows volume:**
   - Look for speaker icon in system tray
   - Ensure volume is not muted
   - Increase volume to 100%

2. **Check application settings** (if available):
   - Run application as Administrator
   - Look for sound preferences

3. **Test system sound:**
   - Open Settings → Sounds
   - Click "Test" button
   - Verify speakers work

4. **Check speakers/headphones:**
   - Ensure speakers are powered on
   - Try plugged-in speakers
   - Check if audio is working in other applications

---

## Data & File Issues

### Issue: Alarms saved but don't appear after restart

**Cause:** Files might be hidden or in wrong location

**Solution:**
1. **Show hidden files:**
   - Open File Explorer
   - View → Show hidden files, folders, and drives
   - Look for `alarms_pro.txt`

2. **Check file location:**
   - Should be in same folder as `Lazy Alarm Project.exe`
   - Not in `%AppData%` or other system directories

3. **Restore from backup:**
   - Windows File History might have older versions
   - File Explorer → History tab → Select older version

### Issue: "wakeup_history.txt" is very large / consuming disk space

**Solution:**
1. **Archive old history:**
   - Open `wakeup_history.txt` with Notepad
   - Copy old entries to `wakeup_history_backup.txt`
   - Delete old entries from active file

2. **Clear history (if supported by application):**
   - Look for "Clear History" option in menu (if available)
   - Confirm and restart

---

## Windows Compatibility Issues

### Issue: "This program is not compatible with this version of Windows"

**Solution:**
1. **Run in compatibility mode:**
   - Right-click .exe → Properties → Compatibility tab
   - Try running in compatibility mode for Windows 10 or 11
   - Apply and OK

2. **Run as Administrator:**
   - Right-click .exe → Run as Administrator

3. **Update Windows:**
   - Ensure Windows is fully updated
   - Install latest patches

### Issue: Windows Defender or antivirus blocks the application

**Solution:**
1. **Add to whitelist:**
   - Open Windows Defender / antivirus software
   - Add `Lazy Alarm Project.exe` to exclusions
   - Restart

2. **If using 3rd-party antivirus:**
   - Open antivirus settings
   - Look for "Quarantine" or "Blocked" items
   - Restore `Lazy Alarm Project.exe`

3. **Report false positive:**
   - Contact your antivirus vendor (file is safe)
   - File an issue on GitHub

---

## Debug/Advanced Issues

### Issue: Application crashes on startup

**Troubleshooting:**

1. **Check error message:**
   - Write down exact error
   - Google the error code
   - File a GitHub issue with the message

2. **Try safe mode:**
   - Delete both `alarms_pro.txt` and `wakeup_history.txt`
   - Run application again
   - Recreate one simple alarm

3. **Rebuild from source:**
   - If you have Visual Studio:
   - Clean Solution (`Ctrl + Alt + F7`)
   - Build Solution (`Ctrl + Shift + B`)
   - Run Debug version

### Getting Help

If you've tried everything above:

1. **Gather information:**
   - Windows version (Settings → About)
   - Error message (screenshot)
   - Steps to reproduce
   - What you've already tried

2. **Open a GitHub issue:**
   - Visit: https://github.com/yourusername/lazy-alarm-pro/issues
   - Click "New Issue"
   - Include all gathered information
   - Add label: `bug`

3. **Be specific:**
   ```
   **Describe the bug:**
   Alarm doesn't trigger at 6:30 AM

   **To Reproduce:**
   1. Set alarm for 6:30 AM
   2. Set to Hardcore mode
   3. Wait until 6:30...
   4. Alarm doesn't trigger

   **Expected behavior:**
   Alarm should trigger with challenge

   **Environment:**
   - Windows 11 23H2
   - System time is correct
   - Application is running
   ```

---

## Quick Reference

| Issue | Quick Fix |
|-------|-----------|
| No DLL found | Install Visual C++ Redistributable |
| Won't compile | Ensure NOMINMAX is first line |
| Alarm doesn't trigger | Check system time & alarm is enabled |
| Can't close window | Solve the challenge first (working as designed) |
| No sound | Check Windows volume, verify speakers |
| Alarms lost | Check if `alarms_pro.txt` exists |
| Crashes | Delete .txt files and restart |
| High CPU | Close background apps |

---

**Still stuck?** Open an issue on GitHub and we'll help you troubleshoot!
