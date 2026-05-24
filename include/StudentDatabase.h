#ifndef STUDENT_DATABASE_H
#define STUDENT_DATABASE_H

#include "Student.h"
#include <vector>
#include <string>

class StudentDatabase {
private:
    std::vector<Student> students;
    std::string databaseFile;

public:
    // Constructor
    StudentDatabase(const std::string& filename = "data/students.csv");

    // CRUD Operations
    bool addStudent(const Student& student);
    Student* getStudentByID(const std::string& id);
    bool updateStudent(const Student& student);
    bool deleteStudent(const std::string& id);

    // Search operations
    std::vector<Student> searchByName(const std::string& name);
    std::vector<Student> searchByDepartment(const std::string& dept);
    std::vector<Student> searchByEmail(const std::string& email);

    // File operations
    bool loadFromFile();
    bool saveToFile();
    bool exportToCSV(const std::string& filename);

    // Utility methods
    int getTotalStudents() const;
    void displayAllStudents() const;
    bool studentExists(const std::string& id);
    std::vector<Student> getAllStudents() const;
};

#endif // STUDENT_DATABASE_H
