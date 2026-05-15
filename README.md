# 🏥 MediCore Hospital Management System

A full-featured Hospital Management System built in **C++** with an **SFML graphical interface**. MediCore supports three user roles — Patient, Doctor, and Admin — and manages appointments, prescriptions, billing, and medical records with persistent file-based storage.

---

## 📸 Features

### 👤 Patient
- Book appointments by doctor specialization
- Cancel appointments with automatic fee refund
- View appointments sorted by date
- View medical records and prescriptions
- View and pay bills
- Top up account balance

### 🩺 Doctor
- View today's appointments
- Mark appointments as completed or no-show
- Write prescriptions for completed appointments
- View patient medical history

### 🛠️ Admin
- Add and remove doctors
- View all patients, doctors, and appointments
- View unpaid and overdue bills
- Discharge patients
- View security log
- Generate daily reports

---

## 🗂️ Project Structure

```
MediCore/
│
├── Core Classes
│   ├── Person.h / .cpp          ← Abstract base class
│   ├── Patient.h / .cpp         ← Patient user
│   ├── Doctor.h / .cpp          ← Doctor user
│   ├── admin.h / .cpp           ← Admin user
│   ├── appointment.h / .cpp     ← Appointment entity
│   ├── Bill.h / .cpp            ← Billing entity
│   ├── perscription.h / .cpp    ← Prescription entity
│   ├── Name.h / .cpp            ← Name helper
│   ├── Address.h / .cpp         ← Address helper
│   ├── Date.h / .cpp            ← Date helper
│   ├── Time.h / .cpp            ← TimeSlot helper
│
├── Utility Classes
│   ├── Template.h / .cpp        ← Generic Storage<T> class
│   ├── FileHandler.h / .cpp     ← All file I/O operations
│   ├── Validator.h / .cpp       ← All input validation
│   ├── GUI.h / .cpp             ← SFML graphical interface
│   ├── MyString.h / .cpp        ← Custom string class
│
├── Exception Classes
│   ├── HospitalException.h / .cpp
│   ├── FileNotFoundException.h / .cpp
│   ├── InsufficientFundsException.h / .cpp
│   ├── InvalidInputException.h / .cpp
│   └── SlotUnavailableException.h / .cpp
│
├── Data Files
│   ├── patients.txt
│   ├── doctors.txt
│   ├── appointments.txt
│   ├── prescriptions.txt
│   ├── bills.txt
│   ├── admin.txt
│   ├── security_log.txt
│   └── discharged.txt
│
├── DejaVuSans.ttf               ← Font file for SFML
└── main.cpp                     ← Entry point
```

---

## 📁 File Formats

All data is stored in comma-separated `.txt` files:

```
patients.txt
patient_id,name,age,gender,contact,password,balance
1,Ahmed Ali,28,M,03001234567,pass123,5000.00

doctors.txt
doctor_id,name,specialization,contact,password,fee
1,Dr. Sara Khan,Cardiology,03111234567,doc456,1500.00

appointments.txt
appointment_id,patient_id,doctor_id,date,time_slot,status
1,1,1,15-04-2025,09:00,completed

prescriptions.txt
prescription_id,appointment_id,patient_id,doctor_id,date,medicines,notes
1,1,1,1,15-04-2025,Paracetamol 500mg;Amoxicillin 250mg,Take after meals

bills.txt
bill_id,patient_id,appointment_id,amount,status,date
1,1,1,1500.00,paid,15-04-2025

security_log.txt
timestamp,role,entered_id,result
15-04-2025 09:32:11,Patient,99,FAILED
```

---

## ⚙️ OOP Concepts Used

| Concept | Where Used |
|---|---|
| Inheritance | Patient, Doctor, Admin inherit from Person |
| Abstract Class | Person has pure virtual Display() and login() |
| Operator Overloading | ==, +=, -=, <<  on Patient, Doctor, Appointment |
| Templates | Storage\<T\> generic container class |
| Exception Handling | Custom exception hierarchy |
| File I/O | FileHandler class (only class with file access) |
| Singleton Pattern | GUI class — one window throughout |
| Static Members | Admin::count, Storage size tracking |
| Friend Functions | operator<< for formatted output |
| Pointers & Dynamic Memory | All entities stored as pointers in Storage\<T\> |

---

## 🖥️ Requirements

- **OS:** Linux (Ubuntu 20.04+) or Windows
- **Compiler:** GCC / G++ with C++17 support
- **Library:** SFML 2.x

---

## 🔧 Installation & Setup

### Ubuntu / Linux

**1. Install dependencies:**
```bash
sudo apt update
sudo apt install build-essential g++ libsfml-dev -y
```

**2. Clone the repository:**
```bash
git clone https://github.com/yourusername/MediCore.git
cd MediCore
```

**3. Compile:**
```bash
g++ -std=c++17 *.cpp -o MediCore -I. -lsfml-graphics -lsfml-window -lsfml-system
```

**4. Run:**
```bash
./MediCore
```

### Windows (MinGW)

**1.** Download SFML from [sfml-dev.org](https://www.sfml-dev.org/download.php) (GCC 64-bit version)

**2.** Extract to `C:\SFML`

**3.** Compile:
```bash
g++ -std=c++17 *.cpp -o MediCore.exe -I. -IC:/SFML/include -LC:/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system
```

**4.** Copy DLL files from `C:\SFML\bin\` to your project folder, then run:
```bash
MediCore.exe
```

---

## 🚀 How to Use

**On startup** the login screen appears:

```
Welcome to MediCore Hospital Management System
===============================================
1. Patient
2. Doctor
3. Admin
4. Exit
```

- Press **1-4** on keyboard or **click** the button to select
- Enter your **ID** and **Password** to login
- After **3 failed attempts** the session locks and event is logged to `security_log.txt`

---

## 🔑 Default Credentials

| Role | ID | Password |
|---|---|---|
| Admin | 1 | admin123 |
| Doctor | 1 | doc456 |
| Patient | 1 | pass123 |

> ⚠️ Change default passwords after first login.

---

## ⏰ Available Time Slots

Appointments can be booked in these fixed daily slots:

| Slot | Time |
|---|---|
| 1 | 09:00 |
| 2 | 10:00 |
| 3 | 11:00 |
| 4 | 12:00 |
| 5 | 13:00 |
| 6 | 14:00 |
| 7 | 15:00 |
| 8 | 16:00 |

---

## 🛡️ Exception Handling

| Exception | Thrown When |
|---|---|
| `FileNotFoundException` | Required file cannot be opened on startup |
| `InsufficientFundsException` | Patient balance less than doctor fee |
| `InvalidInputException` | User enters invalid input |
| `SlotUnavailableException` | Time slot already booked |

---

## 👨‍💻 Author

**Muhammad Saad**
BS Computer Science
Semester Project — Object Oriented Programming

---

## 📄 License

This project is for educational purposes only.
