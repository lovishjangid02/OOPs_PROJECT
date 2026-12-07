# Coaching Institute Batch & Fee Tracker (P149)

## Project Overview

The **Coaching Institute Batch & Fee Tracker** is a console-based C++ application developed to manage batches, student admissions, and fee records in a coaching institute.

This project uses basic Object-Oriented Programming (OOPS) concepts to make student and fee management simple.

## Features

- Create new batches.
- Add students to batches.
- Prevent duplicate student IDs.
- Check batch capacity before admission.
- Track total student enrolments.
- Record student fee payments.
- Display batch-wise student reports.
- Display pending fee reports.
- Save admission and payment records in a text file.
- Handle errors using exception handling.

## Technologies Used

- C++
- Object-Oriented Programming (OOPS)
- File Handling
- Exception Handling
- VS Code
- GCC / MinGW Compiler

## OOPS Concepts Used

| Concept | Usage |
|---|---|
| Classes and Objects | Student, Batch, and Institute classes |
| Constructors | Initialize student and batch details |
| Static Member | Count total student enrolments |
| Array of Objects | Store multiple students and batches |
| File Handling | Save admission and fee records |
| Exception Handling | Handle duplicate IDs and full batches |

## Project Structure

```text
OOPs_PROJECT/
│
├── tracker.cpp
├── README.md
└── .gitignore
```

## How to Run the Project

### 1. Clone the Repository

```bash
git clone https://github.com/lovishjangid02/OOPs_PROJECT.git
```

### 2. Open the Project Folder

```bash
cd OOPs_PROJECT
```

### 3. Compile the Program

```bash
g++ tracker.cpp -o tracker
```

### 4. Run the Program

```bash
tracker.exe
```

## Main Menu

The application provides the following options:

1. Create Batch
2. Add Student
3. Pay Fee
4. Display Batch Report
5. Total Enrolments
6. Exit
7. Pending Fee Report

## File Handling

The program stores admission and fee payment records in a text file named `admissions.txt`.

New records are appended to the file whenever a student is admitted or makes a fee payment.

**Note:** The current version saves records in the file but does not automatically reload batch and student data when the program restarts.

## Project Objective

The main objective of this project is to understand and implement basic OOPS concepts in C++ through a practical student and fee management system.

## Developed By

**Lovish Jangid**