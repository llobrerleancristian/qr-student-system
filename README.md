# QR-Based Student Information System

A C++ application for managing student information using QR codes. This system allows you to generate QR codes for students, scan them to retrieve information, and manage a database of students.

## Features

- **QR Code Generation**: Generate unique QR codes for each student containing their ID
- **QR Code Scanning**: Scan and decode QR codes to retrieve student information
- **Student Database**: Store and manage student records (name, ID, email, phone, DOB, etc.)
- **CRUD Operations**: Create, Read, Update, and Delete student records
- **Search Functionality**: Search for students by ID, name, or email
- **Attendance Tracking**: Track student attendance using QR codes
- **Export/Import**: Export and import student data

## Project Structure

```
qr-student-system/
├── src/
│   ├── main.cpp
│   ├── Student.cpp
│   ├── StudentDatabase.cpp
│   ├── QRCodeGenerator.cpp
│   ├── QRCodeScanner.cpp
│   └── MenuSystem.cpp
├── include/
│   ├── Student.h
│   ├── StudentDatabase.h
│   ├── QRCodeGenerator.h
│   ├── QRCodeScanner.h
│   └── MenuSystem.h
├── data/
│   ├── students.csv
│   └── attendance.csv
├── CMakeLists.txt
├── Makefile
└── README.md
```

## Requirements

- C++ 11 or higher
- CMake 3.10 or higher
- GCC or Clang compiler

## Installation

### Using CMake

```bash
mkdir build
cd build
cmake ..
make
```

### Using Make

```bash
make
```

## Usage

Run the application:

```bash
./qr-student-system
```

## Menu Options

1. **Add New Student** - Register a new student and generate QR code
2. **View Student Info** - Display student information by ID
3. **Search Student** - Search by name or email
4. **Update Student** - Modify student information
5. **Delete Student** - Remove a student record
6. **Generate QR Code** - Create QR code for existing student
7. **Scan QR Code** - Decode QR code and display information
8. **Mark Attendance** - Record student attendance using QR code
9. **View Attendance Report** - View attendance history
10. **Export Data** - Save all records to CSV
11. **Exit** - Close the application

## Building the Project

### CMake Build

```bash
mkdir -p build
cd build
cmake ..
cmake --build .
```

### Direct Compilation

```bash
g++ -std=c++11 -o qr-student-system src/*.cpp -I./include
```

## License

MIT License

## Author

Developed as a student management system with QR code integration.
