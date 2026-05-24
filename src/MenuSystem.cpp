#include "MenuSystem.h"
#include <iostream>
#include <limits>
#include <cstdlib>

MenuSystem::MenuSystem() : database("data/students.csv") {}

void MenuSystem::run() {
    int choice = 0;
    
    std::cout << "\n===== QR-Based Student Information System =====";
    std::cout << "\nStarting system..." << std::endl;
    
    while (true) {
        displayMainMenu();
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                addNewStudent();
                break;
            case 2:
                viewStudentInfo();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                generateQRCode();
                break;
            case 7:
                scanQRCode();
                break;
            case 8:
                markAttendance();
                break;
            case 9:
                viewAttendanceReport();
                break;
            case 10:
                exportData();
                break;
            case 11:
                std::cout << "\nThank you for using QR Student System. Goodbye!" << std::endl;
                return;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
        pause();
    }
}

void MenuSystem::displayMainMenu() const {
    std::cout << "\n====== MAIN MENU ======" << std::endl;
    std::cout << "1. Add New Student" << std::endl;
    std::cout << "2. View Student Info" << std::endl;
    std::cout << "3. Search Student" << std::endl;
    std::cout << "4. Update Student" << std::endl;
    std::cout << "5. Delete Student" << std::endl;
    std::cout << "6. Generate QR Code" << std::endl;
    std::cout << "7. Scan QR Code" << std::endl;
    std::cout << "8. Mark Attendance" << std::endl;
    std::cout << "9. View Attendance Report" << std::endl;
    std::cout << "10. Export Data" << std::endl;
    std::cout << "11. Exit" << std::endl;
    std::cout << "======================" << std::endl;
}

void MenuSystem::addNewStudent() {
    std::cout << "\n===== ADD NEW STUDENT =====" << std::endl;
    
    std::string id, fname, lname, email, phone, dob, dept, course;
    double gpa;
    
    std::cout << "Enter Student ID: ";
    std::getline(std::cin, id);
    
    std::cout << "Enter First Name: ";
    std::getline(std::cin, fname);
    
    std::cout << "Enter Last Name: ";
    std::getline(std::cin, lname);
    
    std::cout << "Enter Email: ";
    std::getline(std::cin, email);
    
    std::cout << "Enter Phone Number: ";
    std::getline(std::cin, phone);
    
    std::cout << "Enter Date of Birth (DD/MM/YYYY): ";
    std::getline(std::cin, dob);
    
    std::cout << "Enter Department: ";
    std::getline(std::cin, dept);
    
    std::cout << "Enter Course: ";
    std::getline(std::cin, course);
    
    std::cout << "Enter GPA: ";
    std::cin >> gpa;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    Student newStudent(id, fname, lname, email, phone, dob, dept, course, gpa);
    
    if (database.addStudent(newStudent)) {
        std::cout << "\nStudent added successfully!" << std::endl;
        newStudent.displayInfo();
        
        // Offer to generate QR code
        std::cout << "Generate QR code for this student? (y/n): ";
        char choice;
        std::cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            std::cout << qrGenerator.generateASCIIQRCode(id);
        }
    } else {
        std::cout << "Failed to add student." << std::endl;
    }
}

void MenuSystem::viewStudentInfo() {
    std::cout << "\n===== VIEW STUDENT INFO =====" << std::endl;
    std::cout << "Enter Student ID: ";
    std::string id;
    std::getline(std::cin, id);
    
    Student* student = database.getStudentByID(id);
    if (student) {
        student->displayInfo();
    } else {
        std::cout << "Student not found." << std::endl;
    }
}

void MenuSystem::searchStudent() {
    std::cout << "\n===== SEARCH STUDENT =====" << std::endl;
    std::cout << "Search by: (1) Name, (2) Department, (3) Email? Enter choice: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    std::vector<Student> results;
    
    if (choice == 1) {
        std::cout << "Enter name to search: ";
        std::string name;
        std::getline(std::cin, name);
        results = database.searchByName(name);
    } else if (choice == 2) {
        std::cout << "Enter department: ";
        std::string dept;
        std::getline(std::cin, dept);
        results = database.searchByDepartment(dept);
    } else if (choice == 3) {
        std::cout << "Enter email: ";
        std::string email;
        std::getline(std::cin, email);
        results = database.searchByEmail(email);
    }
    
    if (results.empty()) {
        std::cout << "No students found." << std::endl;
    } else {
        std::cout << "\nSearch Results: " << results.size() << " student(s) found.\n" << std::endl;
        for (const auto& student : results) {
            student.displayInfo();
        }
    }
}

void MenuSystem::updateStudent() {
    std::cout << "\n===== UPDATE STUDENT =====" << std::endl;
    std::cout << "Enter Student ID: ";
    std::string id;
    std::getline(std::cin, id);
    
    Student* student = database.getStudentByID(id);
    if (!student) {
        std::cout << "Student not found." << std::endl;
        return;
    }
    
    std::cout << "\nCurrent information:" << std::endl;
    student->displayInfo();
    
    std::cout << "\nEnter new details (or press Enter to skip):\n";
    
    std::string fname = student->getFirstName();
    std::cout << "First Name [" << fname << "]: ";
    std::string input;
    std::getline(std::cin, input);
    if (!input.empty()) fname = input;
    
    std::string lname = student->getLastName();
    std::cout << "Last Name [" << lname << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) lname = input;
    
    Student updated = *student;
    updated.setFirstName(fname);
    updated.setLastName(lname);
    
    if (database.updateStudent(updated)) {
        std::cout << "Student updated successfully!" << std::endl;
    } else {
        std::cout << "Failed to update student." << std::endl;
    }
}

void MenuSystem::deleteStudent() {
    std::cout << "\n===== DELETE STUDENT =====" << std::endl;
    std::cout << "Enter Student ID: ";
    std::string id;
    std::getline(std::cin, id);
    
    Student* student = database.getStudentByID(id);
    if (!student) {
        std::cout << "Student not found." << std::endl;
        return;
    }
    
    student->displayInfo();
    std::cout << "\nAre you sure you want to delete this student? (y/n): ";
    char choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (choice == 'y' || choice == 'Y') {
        if (database.deleteStudent(id)) {
            std::cout << "Student deleted successfully." << std::endl;
        } else {
            std::cout << "Failed to delete student." << std::endl;
        }
    }
}

void MenuSystem::generateQRCode() {
    std::cout << "\n===== GENERATE QR CODE =====" << std::endl;
    std::cout << "Enter Student ID: ";
    std::string id;
    std::getline(std::cin, id);
    
    Student* student = database.getStudentByID(id);
    if (!student) {
        std::cout << "Student not found." << std::endl;
        return;
    }
    
    std::string data = id + "|" + student->getFullName() + "|" + student->getEmail();
    std::cout << qrGenerator.generateASCIIQRCode(data);
}

void MenuSystem::scanQRCode() {
    std::cout << "\n===== SCAN QR CODE =====" << std::endl;
    std::cout << "Enter QR code data or Student ID: ";
    std::string data;
    std::getline(std::cin, data);
    
    if (qrScanner.verifyQRCode(data)) {
        std::string decodedData = qrScanner.decodeQRCode(data);
        Student* student = database.getStudentByID(decodedData);
        if (student) {
            student->displayInfo();
        } else {
            std::cout << "Student not found for QR data: " << data << std::endl;
        }
    } else {
        std::cout << "Invalid QR code: " << qrScanner.getLastError() << std::endl;
    }
}

void MenuSystem::markAttendance() {
    std::cout << "\n===== MARK ATTENDANCE =====" << std::endl;
    std::cout << "Enter Student ID: ";
    std::string id;
    std::getline(std::cin, id);
    
    Student* student = database.getStudentByID(id);
    if (student) {
        std::cout << "Attendance marked for: " << student->getFullName() << std::endl;
        // In a real system, this would log attendance to a file
    } else {
        std::cout << "Student not found." << std::endl;
    }
}

void MenuSystem::viewAttendanceReport() {
    std::cout << "\n===== ATTENDANCE REPORT =====" << std::endl;
    std::cout << "Attendance tracking feature coming soon!" << std::endl;
}

void MenuSystem::exportData() {
    std::cout << "\n===== EXPORT DATA =====" << std::endl;
    std::cout << "Enter filename (default: export.csv): ";
    std::string filename;
    std::getline(std::cin, filename);
    
    if (filename.empty()) {
        filename = "export.csv";
    }
    
    if (database.exportToCSV(filename)) {
        std::cout << "Data exported successfully." << std::endl;
    } else {
        std::cout << "Failed to export data." << std::endl;
    }
}

std::string MenuSystem::getInput(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

void MenuSystem::pause(const std::string& message) {
    std::cout << "\n" << message << std::endl;
    std::cin.ignore();
}

void MenuSystem::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
