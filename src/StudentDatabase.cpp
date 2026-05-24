#include "StudentDatabase.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <sstream>

StudentDatabase::StudentDatabase(const std::string& filename) 
    : databaseFile(filename) {
    loadFromFile();
}

bool StudentDatabase::addStudent(const Student& student) {
    // Check if student already exists
    if (studentExists(student.getStudentID())) {
        std::cerr << "Error: Student with ID " << student.getStudentID() << " already exists!" << std::endl;
        return false;
    }
    students.push_back(student);
    saveToFile();
    return true;
}

Student* StudentDatabase::getStudentByID(const std::string& id) {
    for (auto& student : students) {
        if (student.getStudentID() == id) {
            return &student;
        }
    }
    return nullptr;
}

bool StudentDatabase::updateStudent(const Student& student) {
    for (auto& s : students) {
        if (s.getStudentID() == student.getStudentID()) {
            s = student;
            saveToFile();
            return true;
        }
    }
    return false;
}

bool StudentDatabase::deleteStudent(const std::string& id) {
    auto it = std::find_if(students.begin(), students.end(),
        [&id](const Student& s) { return s.getStudentID() == id; });
    
    if (it != students.end()) {
        students.erase(it);
        saveToFile();
        return true;
    }
    return false;
}

std::vector<Student> StudentDatabase::searchByName(const std::string& name) {
    std::vector<Student> results;
    for (const auto& student : students) {
        if (student.getFirstName().find(name) != std::string::npos || 
            student.getLastName().find(name) != std::string::npos) {
            results.push_back(student);
        }
    }
    return results;
}

std::vector<Student> StudentDatabase::searchByDepartment(const std::string& dept) {
    std::vector<Student> results;
    for (const auto& student : students) {
        if (student.getDepartment() == dept) {
            results.push_back(student);
        }
    }
    return results;
}

std::vector<Student> StudentDatabase::searchByEmail(const std::string& email) {
    std::vector<Student> results;
    for (const auto& student : students) {
        if (student.getEmail() == email) {
            results.push_back(student);
        }
    }
    return results;
}

bool StudentDatabase::loadFromFile() {
    std::ifstream file(databaseFile);
    if (!file.is_open()) {
        std::cout << "Database file not found. Starting with empty database." << std::endl;
        return false;
    }
    
    students.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            students.push_back(Student::fromCSVString(line));
        }
    }
    file.close();
    return true;
}

bool StudentDatabase::saveToFile() {
    std::ofstream file(databaseFile);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing!" << std::endl;
        return false;
    }
    
    for (const auto& student : students) {
        file << student.toCSVString() << std::endl;
    }
    file.close();
    return true;
}

bool StudentDatabase::exportToCSV(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for export!" << std::endl;
        return false;
    }
    
    // Write header
    file << "StudentID,FirstName,LastName,Email,Phone,DOB,EnrollmentDate,Department,Course,GPA" << std::endl;
    
    // Write data
    for (const auto& student : students) {
        file << student.toCSVString() << std::endl;
    }
    file.close();
    std::cout << "Data exported successfully to " << filename << std::endl;
    return true;
}

int StudentDatabase::getTotalStudents() const {
    return students.size();
}

void StudentDatabase::displayAllStudents() const {
    if (students.empty()) {
        std::cout << "No students in the database." << std::endl;
        return;
    }
    
    std::cout << "\n========== ALL STUDENTS ==========\n";
    std::cout << std::left << std::setw(12) << "ID" << std::setw(20) << "Name" 
              << std::setw(25) << "Email" << std::setw(15) << "Department" << "GPA" << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    
    for (const auto& student : students) {
        std::cout << std::left << std::setw(12) << student.getStudentID() 
                  << std::setw(20) << student.getFullName()
                  << std::setw(25) << student.getEmail()
                  << std::setw(15) << student.getDepartment()
                  << student.getGPA() << std::endl;
    }
    std::cout << "\n================================\n" << std::endl;
}

bool StudentDatabase::studentExists(const std::string& id) {
    return getStudentByID(id) != nullptr;
}

std::vector<Student> StudentDatabase::getAllStudents() const {
    return students;
}
