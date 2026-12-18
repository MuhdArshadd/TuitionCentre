# 🎓 Tuition Centre Management System (CLI)

![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![PostgreSQL](https://img.shields.io/badge/PostgreSQL-316192?style=for-the-badge&logo=postgresql&logoColor=white)
![Visual Studio](https://img.shields.io/badge/Visual_Studio_2026-5C2D91?style=for-the-badge&logo=visual%20studio&logoColor=white)

## 📘 Overview
This Tuition Centre Management System is a robust Command Line Interface (CLI) application built using C++ and Object-Oriented Programming (OOP) principles. Originally developed as a prototype project at Universiti Teknikal Malaysia Melaka (UTeM), it has been heavily refactored and upgraded to utilize **PostgreSQL** for enterprise-grade transactional safety and relational data integrity.

The system addresses operational inefficiencies faced by tuition centers by streamlining student enrollment, tutor assignments, fee management, and feedback collection.

## Browser demo

[Open the live demo](https://tuitioncentre-demo.vercel.app/). Type menu numbers on desktop or tap options on mobile. The demo simulates student, tutor, and admin workflows with fictional records. A refresh restores the starting data.

To run the demo locally, serve `web-demo/` over HTTP, for example with `python -m http.server 8000 --directory web-demo`, and open http://localhost:8000/.

## ✨ Key Features & Modules

The application is architected using a multi-file OOP structure, separating concerns across several core modules:

### 🔐 1. User Authentication & Roles
* **Students:** Can register (validating for ages 16-17), securely log in, and manage their contact information.
* **Tutors:** Can register their subject expertise and availability, securely log in, and update their profiles.
* **Admin:** Centralized oversight account for system management.

### 📚 2. Subject & Enrollment Module
* **Dynamic Quotas:** Students can enroll or unroll from subjects. The system automatically tracks class capacity (max 15 students) in real-time.
* **Timetable Generation:** Students can view a consolidated timetable of their enrolled subjects, including tutor details and lesson dates via safe `LEFT JOIN` operations.

### 💳 3. Payment & Financial Module
* **Automated Fee Calculation:** The system aggregates unpaid subjects and generates total tuition fees dynamically.
* **Payment Simulation:** Students can simulate online banking payments, which updates their enrollment statuses from `UNPAID` to `PAID` via atomic database transactions.

### 🗣️ 4. Feedback & Quality Assurance
* **Student Feedback:** Students can submit post-enrollment feedback for specific subjects.
* **Tutor/Admin Dashboards:** Tutors and Administrators can query the database to review student feedback and monitor class satisfaction.

### 👥 5. Administration Module
* **Subject Management:** Admins can add new subjects, assign age categories, and safely remove obsolete subjects without violating relational constraints (Foreign Key cascading).
* **User Management:** Admins can view, deactivate, reactivate, or permanently remove Student and Tutor accounts. 

## 🛠️ Technical Architecture & Refinements
* **Memory Management:** Implements modern C++ RAII (Resource Acquisition Is Initialization) to ensure zero memory leaks during database operations.
* **Transactional Safety:** Utilizes `pqxx::work` for all PostgreSQL queries to prevent partial data writes and ensure database integrity.
* **Dependency Management:** Built utilizing Microsoft's `vcpkg` package manager for seamless `libpqxx` integration.

---

## 🚀 How to Run Locally

### Prerequisites
1. **Visual Studio 2026** (Desktop development with C++ workload installed).
2. **PostgreSQL** and **pgAdmin 4** installed.
3. **vcpkg** (Microsoft C++ Package Manager) installed.

### Step 1: Database Setup
1. Open pgAdmin 4 and create a new database named `TuitionCentre`.
2. Open the Query Tool for `TuitionCentre`.
3. Locate the `tuitioncentre_postgres.sql` file in the root of this repository.
4. Copy the contents, paste them into the Query Tool, and execute to build the schema and populate the default data.

### Step 2: Install the PostgreSQL C++ Connector
Open your Windows Command Prompt or PowerShell and navigate to your `vcpkg` installation folder. Run the following commands:

```cmd
.\vcpkg install libpqxx:x64-windows
.\vcpkg integrate install

```

> **Note:** Visual Studio will now automatically detect `#include <pqxx/pqxx>` without requiring manual `.lib` linking.

### Step 3: Configure the Project

1. Clone this repository to your local machine.
2. Open the `.sln` file in Visual Studio 2022.
3. Navigate to `DatabaseConnection.cpp` in the Solution Explorer.
4. Locate the connection string on Line 10:

```cpp
string connectionString = "dbname=TuitionCentre user=postgres password=YOUR_PASSWORD host=127.0.0.1 port=5432";

```

5. Change `YOUR_PASSWORD` to your actual local PostgreSQL password.

### Step 4: Build and Run

1. Ensure your solution platform is set to **x64**.
2. Click **Local Windows Debugger** (or press `F5`) to compile and launch the CLI application.
