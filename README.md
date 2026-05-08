# Koctask - To-Do List & KDE Plasma Widget

A simple, modern To-Do List application built with C++ and Qt6, featuring a desktop application and a KDE Plasma widget (Plasmoid).

<img width="853" height="480" alt="Screenshot_20260509_033932-1" src="https://github.com/user-attachments/assets/4a2ddba0-b739-47cc-994e-7692e064bb57" />


## Prerequisites (Dependencies)

Before installing, you need to install the C++ compiler, CMake, and Qt6 development libraries.

### For Ubuntu / Kubuntu / Debian / Neon:
```bash
sudo apt update
sudo apt install build-essential cmake qt6-base-dev libqt6widgets6
```

### For Arch Linux:
```bash
sudo pacman -S base-devel cmake qt6-base
```

### For Fedora:
```bash
sudo dnf groupinstall "Development Tools"
sudo dnf install cmake qt6-qtbase-devel
```

---

## Quick Installation (Recommended)

If you have `make` installed, you can build the app and install the widget in one command:

```bash
make
```
This will:
1. Compile the C++ application.
2. Copy the binary to the widget's internal folder.
3. Install/Update the Plasma widget.

---

## Manual Installation

### 1. Build the Standalone Application
This will compile the C++ source code into an executable.

```bash
# Create a build directory
mkdir build && cd build

# Configure the project
cmake ..

# Compile the application
make

# (Optional) Run the app to test
./task
```

### 2. Install the KDE Plasma Widget
The widget is located in the `org.kde.koctask` folder. You can install it using `kpackagetool6`.

```bash
# From the project root directory
kpackagetool6 --type Plasma/Applet --install org.kde.koctask/
```

*Note: If you are using Plasma 5, use `plasmapkg2` instead of `kpackagetool6`.*

---

## How to Use

1. **Open the App**: Run the compiled `task` binary (or use the "Edit" button on the widget).
2. **Add Tasks**: Click "+ Tambah Tugas", set the time and description.
3. **Save**: Click "Apply" to save your changes to `task.json`.
4. **Widget**: Add the "Koctask" widget to your panel or desktop. It will read the data from the app automatically.

---

## Project Structure
- `main.cpp`, `MainWindow.*`: Core C++ application logic.
- `TaskItem.*`: UI component for individual task cards.
- `org.kde.koctask/`: Source code for the KDE Plasma widget (QML).
- `task.json`: Data storage for your tasks.
