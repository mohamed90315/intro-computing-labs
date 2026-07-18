# Introduction to Computing: Consolidated Assignments & GPA Project

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Build: GCC](https://img.shields.io/badge/Compiler-GCC-orange.svg)](https://gcc.gnu.org/)

A consolidated, highly refactored, and security-hardened repository of C programs developed for the "Introduction to Computing" subject. This project unifies multiple independent homework assignments and the final project into a singular, interactive terminal dashboard application.

---

## 📌 Project Summary & Core Features

This project provides a robust terminal interface that enables users to easily run, test, and interact with the various programming tasks assigned throughout the term. The refactored version introduces professional programming standards, including **type-safe inputs**, **bounds validation**, **environment variables configuration**, and **memory safety**.

### Core CLI Features
1. **Grade Calculator (Assignment 6 Q8):** Computes weighted exam aggregates (30%, 30%, 40%) using secure float validations.
2. **Projectile Motion Calculator (Assignment 6 Q9):** Calculates real projectile heights and durations. Restructured to use correct degree-to-radian conversion factors and division-by-zero checks.
3. **Daily Hazard Index Classifier (Assignment 7 Q4):** Evaluates air quality scores. Corrected logic bug where low index numbers ($\le 100$) triggered high alert warnings.
4. **Richter Scale Damage Estimator (Assignment 7 Q6):** Evaluates seismic scale bounds to output damage warnings.
5. **Multiples Printer (Assignment 8 Q7):** Outputs multiples of a divisor up to an upper limit. Includes zero-divisor checks to prevent mathematical system crashes.
6. **Factorial Calculator (Assignment 8 Q9):** Calculates factorials using 64-bit integer limits (`unsigned long long`). Implements upper boundaries (capped at 20!) to prevent numeric overflow.
7. **GPA Calculator (Final Project):** A fully featured course grade point average calculator. Improved from the original version to support **weighted credit hours** per class rather than simple grade averages, and includes **strict stack buffer overflow protections** on text inputs.

---

## 🛠️ Built With

* **Programming Language:** C (C99 Standard)
* **Compiler:** GCC (tested with GCC 11.2.0 on Windows)
* **Build System:** GNU Make (Makefile)
* **Runtime Config System:** Dotenv (`.env` parser custom written in C)

---

## 📂 Directory Layout

```text
.
├── .env.example            # Environment variables configuration template
├── .gitignore              # Git ignore rules for builds/config
├── Makefile                # Multi-platform build script
├── README.md               # Project documentation
├── include/                # Header files for declarations
│   ├── assignments.h       # Prototypes for assignments 6, 7, and 8
│   ├── common.h            # Bounded, safe input helper functions
│   ├── env_loader.h        # Lightweight .env loader interface
│   └── gpa.h               # Final GPA calculator interfaces
├── src/                    # Implementation source files
│   ├── assignments.c       # Assignments logic (fortified)
│   ├── common.c            # Buffer flush and validation functions
│   ├── env_loader.c        # Custom C environment parser
│   ├── gpa.c               # Credit-weighted GPA computations
│   └── main.c              # Unified terminal-dashboard entry point
└── docs/                   # Cleaned assignment briefs & reports (No PII)
    ├── Assignment_01_Sheet.pdf
    ├── Assignment_01_Submission.pdf
    ├── Assignment_02_Sheet.pdf
    ├── Assignment_02_Submission.pdf
    ├── Assignment_03_Sheet.pdf
    ├── Assignment_03_Submission.pdf
    ├── Assignment_04_Sheet.pdf
    ├── Assignment_04_Submission.pdf
    ├── Assignment_05_Sheet.pdf
    ├── Assignment_05_Submission.pdf
    ├── Assignment_06_Sheet.pdf
    ├── Assignment_07_Sheet.pdf
    ├── Assignment_08_Sheet.pdf
    ├── Final_Project_Specs.pdf
    └── Final_Project_Report.docx
```

---

## 🚀 Secure Local Setup

### Prerequisites
* **C Compiler:** `gcc` must be installed and added to your system's PATH.
* **Build Tool:** `make` (optional, you can compile directly using GCC).

### Step-by-Step Installation
1. **Clone the Repository:**
   ```bash
   git clone <repository_url>
   cd "Introduction To Computing"
   ```

2. **Setup Environment Variables:**
   Copy the example template file to create a local `.env` configuration file:
   * **On Linux/macOS:**
     ```bash
     cp .env.example .env
     ```
   * **On Windows (PowerShell):**
     ```powershell
     Copy-Item .env.example .env
     ```

3. **Configure Environment Values:**
   Open the `.env` file in your preferred text editor and adjust values as needed:
   ```ini
   # Gravitational acceleration constant (ft/s^2)
   GRAVITY_CONSTANT=32.17

   # Default GPA course credit weighting
   DEFAULT_CREDIT_HOURS=3.0

   # Maximum input boundaries for safety checks
   MAX_COURSES=50
   MAX_FACTORIAL_INPUT=20
   MAX_MULTIPLES_LIMIT=1000000
   ```

---

## 💻 Compilation & Execution

### Option A: Using Makefile (Recommended)
Compile the application by running:
```bash
make
```
To clean up compiled binaries and object files:
```bash
make clean
```

### Option B: Compiling Directly with GCC
If you do not have `make` installed, you can compile all files directly using:
```bash
gcc -Wall -Wextra -Iinclude -O2 -o app.exe src/main.c src/common.c src/env_loader.c src/assignments.c src/gpa.c -lm
```

### Running the Program
After compilation, execute the compiled binary:
* **On Windows:**
  ```powershell
  .\app.exe
  ```
* **On Linux/macOS:**
  ```bash
  ./app
  ```

---

## 📊 Usage Examples & Safety Features

Below is a summary of the hardened behaviors implemented in this refactored project:

### 1. Integer/Float Safe Inputs
* If a user enters non-numeric text (e.g. `"abc"`) when a number is requested, the program flushes the stdin buffer, warns the user, and asks for the input again, preventing infinite loops.
* Closed streams or EOF triggers (like Ctrl+D / Ctrl+Z) are intercepted to prevent CPU hang spikes, exiting the console application cleanly.

### 2. Multiples Printer (Zero Divisor Protection)
When running **Assignment 8 - Question 7**, divisor inputs of `0` are intercepted:
```text
Enter divisor value x (positive or negative, non-zero): 0
[Error] Divisor x cannot be zero (prevents Division by Zero crashes).
Enter divisor value x (non-zero): 3
Enter upper limit range y: 10
Multiples of 3 up to 10:
3 6 9
```

### 3. Credit-Weighted GPA Calculator
The **GPA Calculator** asks for the letter grade, checks case-insensitively against grading models, and prompts for weighted credit values:
```text
[Course 1 of 2]
  Enter the letter grade of the course (e.g. A+, B-, F): A-
  Enter credit hours for this course (1.0 to 6.0, default 3.0): 4.0

[Course 2 of 2]
  Enter the letter grade of the course (e.g. A+, B-, F): B+
  Enter credit hours for this course (1.0 to 6.0, default 3.0): 3.0

========================================
Result:
  - Total Courses:      2
  - Total Credit Hours: 7.00
  - Cumulative GPA:     3.52
========================================
```
* **Formula used:** 
  $$\text{GPA} = \frac{\sum (\text{Course Grade Points} \times \text{Course Credits})}{\sum \text{Course Credits}}$$
