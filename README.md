# University Academic & Research Management System (UARMS)

[![CI](https://github.com/SameeulKhondokerJisan/university-academic-research-management-system/actions/workflows/ci.yml/badge.svg)](https://github.com/SameeulKhondokerJisan/university-academic-research-management-system/actions/workflows/ci.yml)

## Overview
The University Academic & Research Management System (UARMS) is a structured academic enterprise simulation platform developed entirely in ANSI C.

The system models centralized university operations using deterministic structured programming and binary file-based persistence without relying on external databases.

---

## Features

- Secure administrator authentication
- Student record management
- Faculty management
- Course administration
- Student enrollment tracking
- Research record management
- Grade analytics engine
- Timestamp-based audit logging
- Binary file persistence

---

## System Architecture

The system includes the following logical modules:

- Authentication Layer
- Student Management Module
- Faculty Management Module
- Course Management Module
- Enrollment Module
- Research Management Module
- Grade Analytics Engine
- Audit Logging Layer
- Binary Persistence Layer

---

## Authentication System

Features:
- Automatic admin initialization
- Password hashing using the djb2 algorithm (a simple teaching hash, not secure for real credentials; change the default password before using real data)
- Secure binary credential verification
- No plaintext password storage

### Default Credentials
```txt
Username: admin
Password: admin123
```

---

# Modules

## Student Management

Stores:
- Student ID
- Name
- Department
- CGPA

Functions:
- Add student
- View student records

Storage:
```txt
students.dat
```

---

## Faculty Management

Stores:
- Faculty ID
- Name
- Department
- Salary

Functions:
- Add faculty
- View faculty records

Storage:
```txt
faculty.dat
```

---

## Course Management

Stores:
- Course ID
- Course Name
- Credit

Functions:
- Add course
- View course records

Storage:
```txt
courses.dat
```

---

## Enrollment Module

Stores:
- Student ID
- Course ID
- Grade

Functions:
- Enroll student into course
- Store grade information

Storage:
```txt
enrollments.dat
```

---

## Research Management

Stores:
- Research ID
- Title
- Researcher
- Domain

Functions:
- Add research record

Storage:
```txt
research.dat
```

---

## Grade Analytics Engine

Performs statistical analysis on student grades.

### Metrics Computed
- Mean
- Variance
- Standard Deviation

### Formulas Used
```txt
Mean = Σ Grades / N
Variance = Σ (Grade − Mean)² / N
Standard Deviation = √Variance
```

Purpose:
- Evaluate academic performance distribution
- Measure grade variability
- Analyze academic consistency

---

## Audit Logging

All major system activities are recorded in:

```txt
university_logs.txt
```

### Logged Events
- Admin login
- Student addition
- Faculty addition
- Course addition
- Enrollment activity
- Research addition
- Grade analytics execution
- System exit

Each log entry contains timestamp metadata.

---

## Data Storage Design

| File | Purpose |
|------|----------|
| university_users.dat | Authentication records |
| students.dat | Student records |
| faculty.dat | Faculty records |
| courses.dat | Course records |
| enrollments.dat | Enrollment records |
| research.dat | Research records |
| university_logs.txt | Audit logs |

### Binary Storage Advantages
- Structured record alignment
- Faster read/write operations
- Reduced storage overhead
- Persistent data integrity

---

## Build and run

Needs a C compiler (gcc or clang) and make.

```bash
make            # builds ./university_management_system with -std=c11 -Wall -Wextra -Wpedantic
./university_management_system
make test       # smoke test: wrong password, invalid menu input, normal exit, CRLF input, overlong entry
```

Without make: `gcc -std=c11 -O2 university_management_system.c -o university_management_system -lm`. The program creates its `.dat` data files and its log file on first run.

Every entry is read as a whole line and checked, so typing a letter where a number is expected asks again instead of looping forever. An entry longer than its field is refused and asked for again instead of being cut short, and input with Windows line endings works. GitHub Actions builds the program with gcc and clang, with warnings treated as errors, and runs the smoke test on every push and pull request.

---

## Project Report

Design and feature walkthrough: [docs/UMS-project-report.pdf](docs/UMS-project-report.pdf)

---

## Engineering Highlights

- ANSI C structured programming
- Academic workflow abstraction
- File-based database simulation
- Statistical grade analysis
- Deterministic memory usage
- Timestamp-based traceability
- Modular logical segmentation

---

## Project Significance

UARMS demonstrates the implementation of a centralized academic management system using low-level systems programming.

It reflects:
- Academic operational modeling
- Structured data persistence
- Analytical computation integration
- Secure authentication handling
- Enterprise-grade logical organization

---

## Conclusion

The University Academic & Research Management System (UARMS) is a complete academic enterprise simulation platform implemented in pure ANSI C.

It integrates:
- Authentication
- Student Management
- Faculty Management
- Course Administration
- Enrollment Tracking
- Research Management
- Grade Analytics
- Audit Logging

within a structured and deterministic runtime architecture.
