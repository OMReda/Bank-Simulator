# 🏦 C++ Bank Management Simulator

A high-end, secure, and animated console-based Bank Management Simulator built with C++17. This project features a robust Object-Oriented architecture, dynamic ASCII visualizations, and persistent data storage.

![Version](https://img.shields.io/badge/version-1.0.0-blue.svg)
![C++](https://img.shields.io/badge/C++-17-green.svg)
![License](https://img.shields.io/badge/license-MIT-important.svg)

---

## ✨ Key Features

- **🎨 Premium Console UI**: Vibrant ANSI colors and bold typography for a modern terminal experience.
- **📊 Dynamic ASCII Graphs**: Real-time balance trend visualization using standard ASCII symbols.
- **🛡️ Secure Operations**: Numeric account IDs and PIN-protected access.
- **💼 Admin Dashboard**: Global bank statistics and oversight (Admin PIN: `admin123`).
- **💾 Data Persistence**: Automatic saving/loading of accounts and transaction histories via CSV.
- **⚡ Robust Input Handling**: Protected against invalid inputs and terminal crashes.
- **🔊 Sound Alerts**: Windows-integrated sound feedback for success and error states.

---

## 🚀 Getting Started

### Prerequisites

- A C++ compiler (preferably **GCC/MinGW-w64** for Windows).
- Windows OS (to support native Beep and ANSI processing).

### Compilation

Clone the repository and compile using the following command:

```powershell
g++ -std=c++17 main.cpp -o bank_simulator.exe
```

### Running the App

```powershell
.\bank_simulator.exe
```

---

## 🛠️ Architecture

The project follows a clean **OOP (Object-Oriented Programming)** pattern:

- **`main.cpp`**: Entry point and central menu logic.
- **`Bank.h`**: Manages the collection of accounts, authentication, and file I/O.
- **`Account.h`**: Encapsulates user details, balance, and security logic.
- **`Transaction.h`**: Tracks individual financial events with timestamps.
- **`UIManager.h`**: Centralized utility for colors, animations, graphs, and sound.

---

## 📌 Usage Guide

1. **Register**: Create a new account to receive your **Numeric Login ID**.
2. **Login**: Use your ID and PIN to access your personal dashboard.
3. **Graph**: Perform transactions to see your **Balance Trend** update live!
4. **Admin**: Use the code `admin123` to access the Bank Manager panel.

---

## 📜 License

Distributed under the MIT License. See `LICENSE` for more information.

---

**Developed with ❤️ by [OMReda](https://github.com/OMReda)**
