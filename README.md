# 🚨 Lazy Alarm - Desktop Edition

> An anti-procrastination alarm application with adjustable difficulty levels to ensure you actually wake up and start your day!

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C++](https://img.shields.io/badge/Language-C%2B%2B-blue.svg)](https://en.cppreference.com/)
[![Platform](https://img.shields.io/badge/Platform-Windows-0078d4.svg)](#)

## Table of Contents

- [Features](#features)
- [Getting Started](#getting-started)
  - [Prerequisites](#prerequisites)
  - [Installation](#installation)
  - [Building from Source](#building-from-source)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Contributing](#contributing)
- [License](#license)
- [Support](#support)

## Features

🎯 **Core Functionality:**
- ⏰ Set multiple alarms (up to 5 simultaneous)
- 🔁 Daily repeat options for recurring alarms
- 📝 Custom alarm labels for organization
- 💾 Persistent storage of alarm settings
- 📊 Wake-up history tracking

🎮 **Anti-Procrastination Challenge System:**
- **Easy Mode** - Standard alarm with notification
- **Medium Mode** - Requires interaction to dismiss
- **Hardcore Mode** - Intense challenges to force you awake
- 🔊 Progressively increasing alarm intensity
- 🎯 Anti-cheat system to prevent closing the app

🛡️ **Security & Control:**
- Disable/Remove close button during alarm trigger
- Atomic operations for thread safety
- Real-time alarm monitoring

## Getting Started

### Prerequisites

- **Windows Operating System** (7 or later)
- **Visual Studio 2015** or later (with C++ development tools)
- **C++11 or higher** language standard

### Installation

1. **Clone the repository:**
   ```bash
   git clone https://github.com/yourusername/lazy-alarm-pro.git
   cd lazy-alarm-pro
   ```

2. **Download/Install Visual Studio:**
   - If you don't have Visual Studio, download the Community Edition (free)
   - During installation, select "Desktop development with C++"

### Building from Source

1. **Open the Solution:**
   - Open `Lazy Alarm Project.sln` in Visual Studio

2. **Build the Project:**
   - Press `Ctrl + Shift + B` or go to Build → Build Solution

3. **Run the Application:**
   - Press `F5` to start debugging or `Ctrl + F5` for release run
   - Or navigate to `x64/Debug/` or `x64/Release/` folder and run the `.exe`

## Usage

### Starting the Application

```bash
./Lazy Alarm Project.exe
```

### Setting an Alarm

1. Launch the application
2. Select "Add Alarm" from the main menu
3. Enter time (24-hour format: HH:MM)
4. Choose difficulty level:
   - **1** = Easy (simple notification)
   - **2** = Medium (requires interaction)
   - **3** = Hardcore (intense challenges)
5. Enable daily repeat if needed
6. Add custom label (optional)
7. Confirm and save

### Managing Alarms

- **View All Alarms** - See all active and disabled alarms
- **Edit Alarm** - Modify existing alarm settings
- **Enable/Disable** - Toggle alarm on/off without deletion
- **Delete Alarm** - Permanently remove alarm

### Data Files

The application stores data in two files:
- **`alarms_pro.txt`** - Alarm settings and configurations
- **`wakeup_history.txt`** - Historical record of when alarms triggered

## Project Structure

```
lazy-alarm-pro/
├── src/
│   └── lazy_alarm.cpp          # Main application source
├── docs/
│   ├── FEATURES.md             # Detailed feature documentation
│   ├── TROUBLESHOOTING.md      # Common issues and solutions
│   └── DEVELOPER_GUIDE.md      # For contributors
├── Lazy Alarm Project.vcxproj  # Visual Studio project file
├── Lazy Alarm Project.slnx     # Visual Studio solution file
├── README.md                   # This file
├── LICENSE                     # MIT License
├── .gitignore                  # Git ignore rules
├── CONTRIBUTING.md             # Contribution guidelines
└── CODE_OF_CONDUCT.md          # Community standards
```

## Contributing

We welcome contributions from students, developers, and enthusiasts! 

### How to Contribute

1. **Fork** the repository
2. **Create a feature branch:**
   ```bash
   git checkout -b feature/YourFeatureName
   ```
3. **Make your changes** and commit:
   ```bash
   git commit -m "Add: Brief description of changes"
   ```
4. **Push** to your fork:
   ```bash
   git push origin feature/YourFeatureName
   ```
5. **Submit a Pull Request** with a clear description

For detailed guidelines, see [CONTRIBUTING.md](CONTRIBUTING.md)

### Ideas for Contribution

- 🎵 Add custom alarm sounds
- 📱 Cross-platform support (Linux/Mac)
- 🌙 Additional difficulty modes
- 🎨 UI improvements and themes
- 📚 Documentation improvements
- 🐛 Bug fixes and optimizations
- 🧪 Unit tests and test suite

## License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

The MIT License is permissive and allows you to:
- ✅ Use for commercial purposes
- ✅ Modify the code
- ✅ Distribute the software
- ✅ Use it privately
- ⚠️ **Must include license notice**

## Support

### Getting Help

- **Documentation:** Check the [docs/](docs/) folder
- **Issues:** Search existing [GitHub Issues](../../issues)
- **Q&A:** Open a new issue with the `question` label
- **Bug Reports:** Use the issue template provided

### Common Issues

#### "The close button won't respond during alarm"
This is intentional! In Hardcore mode, you must complete the challenge to dismiss the alarm. This is by design.

#### "Alarms not saving"
Ensure the application has write permissions to its directory. Run as Administrator if issues persist.

#### "Build errors with Visual Studio"
- Make sure you have C++ development tools installed
- Rebuild Solution (`Ctrl + Alt + F7`)
- Check that `NOMINMAX` is defined to prevent Windows.h conflicts

## Roadmap

### Planned Features

- [ ] 🌐 Web-based companion dashboard
- [ ] 📱 Mobile app synchronization
- [ ] 🎵 Custom sound library
- [ ] 🧠 Smart alarm prediction using wake patterns
- [ ] ⚡ System tray integration
- [ ] 🌍 Multi-language support
- [ ] 🎯 Integration with calendar apps

## Credits

- **Developer:** [Ahmed Samir Mohamed Ali Abouzeid & Hassan Samir Mohamed Ali Abouzeid]
- **Inspiration:** School of Computer Science and AI - Neural Networks Program
- **Platform:** Windows, C++

## Disclaimer

This project is provided "as is" for educational and personal use. The creators are not responsible for missed alarms or productivity-related consequences. Please set backup alarms for critical wake-up times!

---

**Made with ❤️ by [Ahmed Samir Mohamed Ali Abouzeid & Hassan Samir Mohamed Ali Abouzeid]**

If you find this project helpful, please give it a ⭐ Star to show your support!
