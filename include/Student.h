#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <ctime>

class Student {
private:
    std::string studentID;
    std::string firstName;
    std::string lastName;
    std::string email;
    std::string phone;
    std::string dateOfBirth;
    std::string enrollmentDate;
    std::string department;
    std::string course;
    double gpa;

public:
    // Constructor
    Student();
    Student(const std::string& id, const std::string& fname, const std::string& lname,
            const std::string& email, const std::string& phone, const std::string& dob,
            const std::string& dept, const std::string& course, double gpa);

    // Getters
    std::string getStudentID() const;
    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    std::string getDateOfBirth() const;
    std::string getEnrollmentDate() const;
    std::string getDepartment() const;
    std::string getCourse() const;
    double getGPA() const;

    // Setters
    void setStudentID(const std::string& id);
    void setFirstName(const std::string& fname);
    void setLastName(const std::string& lname);
    void setEmail(const std::string& email);
    void setPhone(const std::string& phone);
    void setDateOfBirth(const std::string& dob);
    void setEnrollmentDate(const std::string& date);
    void setDepartment(const std::string& dept);
    void setCourse(const std::string& course);
    void setGPA(double gpa);

    // Utility methods
    std::string getFullName() const;
    std::string toCSVString() const;
    static Student fromCSVString(const std::string& csvLine);
    void displayInfo() const;
};

#endif // STUDENT_H
