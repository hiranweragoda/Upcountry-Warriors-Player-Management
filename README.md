# Upcountry Warriors Cricket Club - Sports Management System

A console-based sports management system developed in **Modern C++ (C++17)** designed to track player profiles, match statistics, and team performance metrics.

---

## 📌 Project Overview
The system provides a robust command-line interface for cricket club administrators to manage player registrations, assign squad rosters, update live match statistics, analyze team performance metrics, and maintain persistent records.

---

## 🎯 Key Features
- **Player Profile Management:** Add, remove, and search detailed player profiles (Registration Number, Full Name, DOB, Role).
- **Match Statistics Tracking:** Track individual match performance including matches played, runs scored, wickets taken, batting averages, and performance ratings.
- **Team Performance Analytics:** Compute cumulative team runs, total wickets, squad averages, top run scorers, and top wicket takers.
- **Team Roster Management:** Create teams, assign players (up to 2 teams per player), and manage squad rosters.
- **Persistent Data Storage:** Automatic loading and saving of player records and team rosters using file I/O (`players.txt` & `teams.txt`).
- **Secure Administrator Authentication:** Built-in credentials verification to safeguard administrative actions.

---

## 🧠 Software Architecture & OOP Concepts

### 1. Object-Oriented Principles (OOP)
* **Abstraction:** Defined through the `Person` abstract base class with pure virtual methods (`displayDetails()`, `getRole()`).
* **Inheritance:** Derived `Player` class inherits and extends `Person` with specialized cricket-specific attributes.
* **Polymorphism:** Run-time polymorphic behavior with method overriding and base pointer interfaces.
* **Encapsulation:** Protected and private member variables shielded with accessor and mutator methods.
* **Composition & Aggregation:** `Team` encapsulates dynamically referenced player squad rosters.

### 2. Data Structures
* **`std::map<int, std::shared_ptr<Player>>`:** Fast $O(\log N)$ logarithmic key-value lookup for player retrieval by registration number.
* **`std::map<std::string, Team>`:** Key-value associative lookup for team management.
* **`std::vector<std::shared_ptr<Player>>`:** Dynamic array storage for scalable squad roster allocation.
* **`std::shared_ptr` (Smart Pointers):** Automated reference-counted memory management to eliminate memory leaks.

---

## 🛠️ Build and Execution Instructions

### Prerequisites
* C++ Compiler supporting C++17 or higher (GCC / MinGW / Clang / MSVC).

### Compilation
```bash
g++ -std=c++17 Upcountry-Warriors-Player-Management.cpp -o app.exe
```

### Execution
```bash
# Windows
.\app.exe

# Linux / macOS
./app.exe
```

---

## 🔑 Default Credentials
* **Username:** `admin`
* **Password:** `password`

---

## 📄 License
This project is open-source and available under the [MIT License](LICENSE).
