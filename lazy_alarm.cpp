#define NOMINMAX
#include <iostream>
#include <windows.h>
#include <conio.h>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <thread>
#include <atomic>
#include <chrono>
#include <random>
#include <iomanip>
#include <algorithm>

using namespace std;

// ==========================================
// LAZY ALARM PRO - DESKTOP EDITION (C++)
// ==========================================

const int MAX_ALARMS = 5;
const string ALARMS_FILE = "alarms_pro.txt";
const string HISTORY_FILE = "wakeup_history.txt";

struct Alarm
{
    int hour = -1;
    int minute = -1;
    bool enabled = false;
    bool repeatDaily = false;
    int difficulty = 1; // 1: Easy, 2: Medium, 3: Hardcore
    string label = "Alarm";
};

Alarm alarms[MAX_ALARMS];
mt19937 rng(random_device{}());
atomic<bool> isRinging(false);
atomic<int> alarmIntensity(1);

// ==========================================
// CONSOLE & ANTI-CHEAT UTILITIES
// ==========================================

void setConsoleColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void setCloseButtonEnabled(bool enable)
{
    HWND hwnd = GetConsoleWindow();
    if (hwnd != NULL)
    {
        HMENU hMenu = GetSystemMenu(hwnd, FALSE);
        if (hMenu != NULL)
        {
            if (enable)
                EnableMenuItem(hMenu, SC_CLOSE, MF_BYCOMMAND | MF_ENABLED);
            else
                EnableMenuItem(hMenu, SC_CLOSE, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
        }
    }
}

int getNumber(const string& message, int minimum, int maximum)
{
    int number;
    while (true)
    {
        cout << message;
        if (cin >> number && number >= minimum && number <= maximum)
        {
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            return number;
        }
        setConsoleColor(12); // Red
        cout << "Invalid input! Please enter a number between " << minimum << " and " << maximum << ".\n";
        setConsoleColor(7); // Default
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    }
}

// ==========================================
// BACKGROUND ALARM SOUND THREAD
// ==========================================

void alarmSoundLoop()
{
    while (isRinging)
    {
        int level = alarmIntensity.load();
        int baseFreq = 750 + (level * 200);
        int duration = (max)(150, 450 - (level * 50));

        Beep(baseFreq, duration);
        if (!isRinging) break;
        Beep(baseFreq + 250, duration);

        this_thread::sleep_for(chrono::milliseconds((max)(100, 500 - (level * 70))));
    }
}

// ==========================================
// FILE MANAGEMENT (SAVE / LOAD / HISTORY)
// ==========================================

void saveAlarms()
{
    ofstream file(ALARMS_FILE);
    if (!file.is_open()) return;

    for (int i = 0; i < MAX_ALARMS; i++)
    {
        file << alarms[i].hour << " "
             << alarms[i].minute << " "
             << alarms[i].enabled << " "
             << alarms[i].repeatDaily << " "
             << alarms[i].difficulty << "\n";
        file << alarms[i].label << "\n";
    }
    file.close();
}

void loadAlarms()
{
    ifstream file(ALARMS_FILE);
    if (!file.is_open()) return;

    for (int i = 0; i < MAX_ALARMS; i++)
    {
        int h, m, en, rep, diff;
        if (file >> h >> m >> en >> rep >> diff)
        {
            file.ignore((numeric_limits<streamsize>::max)(), '\n');
            string lbl;
            getline(file, lbl);

            if ((h == -1 && m == -1) || (h >= 0 && h <= 23 && m >= 0 && m <= 59))
            {
                alarms[i].hour = h;
                alarms[i].minute = m;
                alarms[i].enabled = (en == 1);
                alarms[i].repeatDaily = (rep == 1);
                alarms[i].difficulty = (diff >= 1 && diff <= 3) ? diff : 1;
                alarms[i].label = lbl.empty() ? "Alarm" : lbl;
            }
        }
    }
    file.close();
}

void logWakeupStats(const string& label, int difficulty, int wrongAttempts, long long secondsTaken)
{
    ofstream file(HISTORY_FILE, ios::app);
    if (!file.is_open()) return;

    SYSTEMTIME st;
    GetLocalTime(&st);

    file << setfill('0') << setw(4) << st.wYear << "-"
         << setw(2) << st.wMonth << "-" << setw(2) << st.wDay << " "
         << setw(2) << st.wHour << ":" << setw(2) << st.wMinute
         << " | Label: " << label
         << " | Diff: " << difficulty
         << " | Time: " << secondsTaken << "s"
         << " | Wrong Tries: " << wrongAttempts << "\n";
    file.close();
}

void viewHistory()
{
    ifstream file(HISTORY_FILE);
    setConsoleColor(11); // Cyan
    cout << "\n========== WAKE-UP ANALYTICS HISTORY ==========\n";
    setConsoleColor(7);

    if (!file.is_open())
    {
        cout << "No wake-up records found yet.\n";
        return;
    }

    string line;
    bool empty = true;
    while (getline(file, line))
    {
        cout << line << "\n";
        empty = false;
    }
    if (empty) cout << "No wake-up records found yet.\n";
    cout << "===============================================\n";
    file.close();
}

// ==========================================
// ALARM MANAGEMENT
// ==========================================

string getDifficultyName(int diff)
{
    if (diff == 1) return "Easy (1 Question)";
    if (diff == 2) return "Medium (2 Questions)";
    return "Hardcore (3 Complex Questions)";
}

void setAlarm()
{
    int slot = getNumber("Choose alarm slot (1-" + to_string(MAX_ALARMS) + "): ", 1, MAX_ALARMS);
    int hour = getNumber("Enter hour (0-23): ", 0, 23);
    int minute = getNumber("Enter minute (0-59): ", 0, 59);

    cout << "Enter alarm label (e.g., University, Fajr, Gym): ";
    string label;
    getline(cin, label);
    if (label.empty()) label = "Alarm " + to_string(slot);

    cout << "\nSelect Difficulty Level:\n";
    cout << "1. Easy (Addition / Subtraction)\n";
    cout << "2. Medium (2 Questions: Multiplication & Mixed)\n";
    cout << "3. Hardcore (3 Multi-step Equations)\n";
    int diff = getNumber("Difficulty (1-3): ", 1, 3);

    int rep = getNumber("Repeat daily? (1 = Yes, 0 = Once): ", 0, 1);

    alarms[slot - 1] = { hour, minute, true, (rep == 1), diff, label };
    saveAlarms();

    setConsoleColor(10); // Green
    cout << "\n[SUCCESS] Alarm '" << label << "' saved for "
         << setfill('0') << setw(2) << hour << ":" << setw(2) << minute << setfill(' ') << "!\n";
    setConsoleColor(7);
}

void viewAlarms()
{
    setConsoleColor(11);
    cout << "\n==================== YOUR ALARMS ====================\n";
    setConsoleColor(7);

    for (int i = 0; i < MAX_ALARMS; i++)
    {
        cout << "Slot " << i + 1 << ": ";
        if (alarms[i].hour == -1)
        {
            cout << "Empty\n";
        }
        else
        {
            cout << setfill('0') << setw(2) << alarms[i].hour << ":"
                 << setw(2) << alarms[i].minute << setfill(' ')
                 << " | [" << alarms[i].label << "] "
                 << "| " << getDifficultyName(alarms[i].difficulty)
                 << " | " << (alarms[i].repeatDaily ? "Daily" : "Once") << " -> ";

            if (alarms[i].enabled)
            {
                setConsoleColor(10);
                cout << "ACTIVE\n";
            }
            else
            {
                setConsoleColor(8);
                cout << "DISABLED\n";
            }
            setConsoleColor(7);
        }
    }
    cout << "=====================================================\n";
}

void toggleOrDeleteAlarm()
{
    viewAlarms();
    int slot = getNumber("Enter slot number to toggle/delete (1-" + to_string(MAX_ALARMS) + "): ", 1, MAX_ALARMS);

    if (alarms[slot - 1].hour == -1)
    {
        cout << "This slot is empty.\n";
        return;
    }

    cout << "1. Enable/Disable Alarm\n2. Delete Alarm\n";
    int action = getNumber("Choose action: ", 1, 2);

    if (action == 1)
    {
        alarms[slot - 1].enabled = !alarms[slot - 1].enabled;
        cout << "Alarm is now " << (alarms[slot - 1].enabled ? "ACTIVE" : "DISABLED") << ".\n";
    }
    else
    {
        alarms[slot - 1] = Alarm();
        cout << "Alarm deleted.\n";
    }
    saveAlarms();
}

// ==========================================
// MATH CHALLENGE ENGINE
// ==========================================

bool askSingleQuestion(int difficulty, int questionNum, int totalQuestions, int& wrongAttempts)
{
    int correctAnswer = 0;
    string questionText;

    if (difficulty == 1) // Easy
    {
        uniform_int_distribution<int> dist(10, 50);
        int a = dist(rng), b = dist(rng);
        if (rng() % 2 == 0)
        {
            correctAnswer = a + b;
            questionText = to_string(a) + " + " + to_string(b);
        }
        else
        {
            if (a < b) swap(a, b);
            correctAnswer = a - b;
            questionText = to_string(a) + " - " + to_string(b);
        }
    }
    else if (difficulty == 2) // Medium
    {
        uniform_int_distribution<int> distA(6, 19);
        uniform_int_distribution<int> distB(4, 15);
        int a = distA(rng), b = distB(rng);
        correctAnswer = a * b;
        questionText = to_string(a) + " * " + to_string(b);
    }
    else // Hardcore
    {
        uniform_int_distribution<int> distA(5, 15);
        uniform_int_distribution<int> distB(4, 12);
        uniform_int_distribution<int> distC(10, 40);
        int a = distA(rng), b = distB(rng), c = distC(rng);
        correctAnswer = (a * b) + c;
        questionText = "(" + to_string(a) + " * " + to_string(b) + ") + " + to_string(c);
    }

    int userAnswer;
    while (true)
    {
        setConsoleColor(14); // Yellow
        cout << "\n[Question " << questionNum << "/" << totalQuestions << "] Solve: " << questionText << " = ?\n";
        setConsoleColor(7);
        cout << "Your Answer: ";

        if (!(cin >> userAnswer))
        {
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            wrongAttempts++;
            if (alarmIntensity < 5) alarmIntensity++;
            setConsoleColor(12);
            cout << "Invalid input! Numbers only! Alarm speed increasing!\n";
            setConsoleColor(7);
            continue;
        }
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');

        if (userAnswer == correctAnswer)
        {
            setConsoleColor(10);
            cout << "Correct!\n";
            setConsoleColor(7);
            return true;
        }
        else
        {
            wrongAttempts++;
            if (alarmIntensity < 5) alarmIntensity++;
            setConsoleColor(12);
            cout << "WRONG! Alarm intensity increased to Level " << alarmIntensity.load() << "!\n";
            setConsoleColor(7);
        }
    }
}

void startChallenge(const string& label, int difficulty)
{
    setCloseButtonEnabled(false); // Prevent closing the window while ringing!
    isRinging = true;
    alarmIntensity = 1;

    thread soundThread(alarmSoundLoop);

    auto startTime = chrono::steady_clock::now();
    int wrongAttempts = 0;
    int totalQuestions = difficulty; // 1 for Easy, 2 for Medium, 3 for Hardcore

    system("cls");
    setConsoleColor(12);
    cout << "**************************************************\n";
    cout << "   WAKE UP! ALARM RINGING: " << label << "\n";
    cout << "   (Window Close Button Disabled Until Solved)\n";
    cout << "**************************************************\n";
    setConsoleColor(7);

    for (int q = 1; q <= totalQuestions; q++)
    {
        askSingleQuestion(difficulty, q, totalQuestions, wrongAttempts);
    }

    // Stop alarm sound
    isRinging = false;
    if (soundThread.joinable())
        soundThread.join();

    setCloseButtonEnabled(true); // Re-enable close button

    auto endTime = chrono::steady_clock::now();
    long long secondsTaken = chrono::duration_cast<chrono::seconds>(endTime - startTime).count();

    // Victory chime
    Beep(1000, 150);
    Beep(1300, 150);
    Beep(1600, 300);

    setConsoleColor(10);
    cout << "\n==================================================\n";
    cout << "   GOOD MORNING! ALARM STOPPED SUCCESSFULLY!\n";
    cout << "   Time Taken: " << secondsTaken << "s | Wrong Attempts: " << wrongAttempts << "\n";
    cout << "==================================================\n";
    setConsoleColor(7);

    logWakeupStats(label, difficulty, wrongAttempts, secondsTaken);
}

// ==========================================
// LIVE STANDBY MONITOR
// ==========================================

void waitForAlarm()
{
    bool hasActive = false;
    for (int i = 0; i < MAX_ALARMS; i++)
        if (alarms[i].enabled) hasActive = true;

    if (!hasActive)
    {
        setConsoleColor(12);
        cout << "\nNo active alarms! Enable or set an alarm first.\n";
        setConsoleColor(7);
        return;
    }

    system("cls");
    setConsoleColor(11);
    cout << "==================================================\n";
    cout << "           LAZY ALARM - STANDBY MODE\n";
    cout << "     Press [ESC] anytime to return to Menu\n";
    cout << "==================================================\n\n";
    setConsoleColor(7);

    viewAlarms();
    cout << "\nMonitoring system clock...\n";

    int lastTriggeredMinute = -1;

    while (true)
    {
        if (_kbhit())
        {
            int ch = _getch();
            if (ch == 27) // ESC key
            {
                cout << "\nReturning to Main Menu...\n";
                return;
            }
        }

        SYSTEMTIME st;
        GetLocalTime(&st);

        cout << "\rCurrent Time: " << setfill('0')
             << setw(2) << st.wHour << ":"
             << setw(2) << st.wMinute << ":"
             << setw(2) << st.wSecond << setfill(' ') << "   " << flush;

        if (st.wMinute != lastTriggeredMinute)
        {
            for (int i = 0; i < MAX_ALARMS; i++)
            {
                if (alarms[i].enabled &&
                    alarms[i].hour == st.wHour &&
                    alarms[i].minute == st.wMinute)
                {
                    lastTriggeredMinute = st.wMinute;

                    if (!alarms[i].repeatDaily)
                    {
                        alarms[i].enabled = false;
                        saveAlarms();
                    }

                    startChallenge(alarms[i].label, alarms[i].difficulty);
                    return;
                }
            }
        }

        this_thread::sleep_for(chrono::milliseconds(250));
    }
}

// ==========================================
// MAIN MENU
// ==========================================

int main()
{
    SetConsoleTitleA("Lazy Alarm Pro - Smart Math Wake-up System");
    loadAlarms();

    int choice;
    do
    {
        setConsoleColor(11);
        cout << "\n====================================\n";
        cout << "        LAZY ALARM PRO (C++)\n";
        cout << "====================================\n";
        setConsoleColor(7);
        cout << "1. Set / Edit Alarm\n";
        cout << "2. View All Alarms\n";
        cout << "3. Enable / Disable / Delete Alarm\n";
        cout << "4. Start Standby Mode (Wait for Alarm)\n";
        cout << "5. Test Alarm Challenge Now\n";
        cout << "6. View Wake-up History & Stats\n";
        cout << "7. Exit\n";
        cout << "====================================\n";

        choice = getNumber("Enter your choice (1-7): ", 1, 7);

        switch (choice)
        {
        case 1: setAlarm(); break;
        case 2: viewAlarms(); break;
        case 3: toggleOrDeleteAlarm(); break;
        case 4: waitForAlarm(); break;
        case 5:
        {
            int diff = getNumber("Choose test difficulty (1=Easy, 2=Medium, 3=Hardcore): ", 1, 3);
            startChallenge("Test Alarm", diff);
            break;
        }
        case 6: viewHistory(); break;
        case 7:
            cout << "\nGoodbye! Stay productive!\n";
            break;
        }
    } while (choice != 7);

    return 0;
}
