<div align="center">

# 🏥 Hospital Management System

**A modular C++ console application for managing patient records, emergency triage, and hospital analytics using core Data Structures.**

[![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Data Structures](https://img.shields.io/badge/Focus-Data%20Structures-4B8BBE?style=for-the-badge)](#data-structures-used)
[![Storage](https://img.shields.io/badge/Storage-File%20Handling%20(.dat)-2EA44F?style=for-the-badge)](#project-structure)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey?style=for-the-badge)](#how-to-run)

</div>

---

## 📌 Overview

The **Hospital Management System** is a menu-driven C++ application built around Object-Oriented Programming and Data Structures & Algorithms (DSA). It handles patient registration, real-time emergency triage based on severity levels, persistent storage in `patients.dat`, and demographic/status reporting.

---

## ✨ Features

### 1. 👤 Patient Module (`hospital.cpp`)
- **Register Patient**: Add new patients with ID validation and duplicate-ID prevention.
- **Display All Patients**: Formatted tabular view of all stored patient records and total count.
- **Search Patient**: Look up individual patient details by ID.
- **Update & Delete**: Modify existing records or remove discharged/deleted entries cleanly from memory and disk.

### 2. 🚨 Emergency & Queue Triage (`emergency.cpp`)
- **Normal Waiting Queue**: Enqueue registered patients into a FIFO waiting queue (`Waiting`).
- **Emergency Priority Queue**: Admit critical patients with a severity rating (`1–5`, where `5` is most critical).
- **Smart Processing**: Automatically prioritizes emergency cases over normal waiting patients and updates status to `Processed`.
- **Duplicate Guard**: Prevents the same patient ID from being added twice across queues.

### 3. 📊 Reports & Analytics (`reports.cpp`)
- **Hospital Summary Statistics**:
  - Status breakdown (`Waiting`, `Emergency`, `Admitted / In Ward`, `Discharged`)
  - Age demographics (`Pediatric <18`, `Adults 18–59`, `Senior Citizens 60+`)
  - Gender distribution (`Male`, `Female`, `Other`)
- **Filter by Status**: List patients matching a selected status category.
- **Search by Disease**: Case-insensitive keyword search across patient disease/injury records.

### 4. 💾 Persistent Storage (`patients.dat`)
- Automatically loads saved patient records on startup and persists every registration, update, deletion, and queue state change to `patients.dat`.

---

## 🧠 Data Structures Used

| Data Structure | STL / Implementation | Role in Project |
| :--- | :--- | :--- |
| **Singly Linked List** | Custom `Node* head` | Stores, traverses, updates, and deletes dynamic patient records |
| **Priority Queue (Max-Heap)** | `std::priority_queue<pair<int, int>>` | Schedules emergency patients by highest severity (`1–5`) first |
| **Queue (FIFO)** | `std::queue<int>` | Manages normal patients in First-Come, First-Served order |
| **Stack (LIFO)** | `std::stack<string>` | Tracks recent activity logs (registrations, updates, deletions, processed cases) |

---

## 📁 Project Structure

```text
HospitalManagementSystem/
├── main.cpp         # Entry point and main navigation menu
├── hospital.h       # Patient struct & Hospital class declarations
├── hospital.cpp     # Patient CRUD operations & file persistence
├── emergency.cpp    # Normal queue & severity-based emergency triage
├── reports.cpp      # Summary statistics, status filter & disease search
├── patients.dat     # Persistent patient database file (plain text)
├── run.bat          # One-click Windows compile & run script
└── README.md        # Project documentation
```

---

## 🚀 How to Run

### Prerequisites
- A C++ compiler such as **GCC / MinGW (`g++`)**

### Option 1: One-Click Run (Windows)
Double-click `run.bat` or run it from Command Prompt:
```bat
run.bat
```

### Option 2: Compile & Run Manually
```bash
g++ *.cpp -o hospital.exe
./hospital.exe
```
*(On Linux/macOS, compile with `g++ *.cpp -o hospital` and run `./hospital`.)*

---

## 🖥️ Console Menu Preview

```text
=============================================================================
                        HOSPITAL MANAGEMENT SYSTEM
=============================================================================
1. Patient Module
2. Emergency Module
3. Reports
4. Exit
=============================================================================
Enter your choice:
```

---

## 👨‍💻 Author

**Chotu Kumar**
- GitHub: [@chotukumar-ai](https://github.com/chotukumar-ai)
  ---

⭐ If you find this project useful, feel free to explore the repository.

*Developed for educational purposes and practical programming experience.*

