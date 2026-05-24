#ifndef MENU_SYSTEM_H
#define MENU_SYSTEM_H

#include "StudentDatabase.h"
#include "QRCodeGenerator.h"
#include "QRCodeScanner.h"
#include <string>

class MenuSystem {
private:
    StudentDatabase database;
    QRCodeGenerator qrGenerator;
    QRCodeScanner qrScanner;

public:
    // Constructor
    MenuSystem();

    // Main menu function
    void run();

private:
    // Menu display
    void displayMainMenu() const;

    // Menu option handlers
    void addNewStudent();
    void viewStudentInfo();
    void searchStudent();
    void updateStudent();
    void deleteStudent();
    void generateQRCode();
    void scanQRCode();
    void markAttendance();
    void viewAttendanceReport();
    void exportData();

    // Utility methods
    std::string getInput(const std::string& prompt);
    void pause(const std::string& message = "Press Enter to continue...");
    void clearScreen();
};

#endif // MENU_SYSTEM_H
