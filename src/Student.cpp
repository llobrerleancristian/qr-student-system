#include "Student.h"
#include <iostream>
#include <sstream>
#include <ctime>

// Default Constructor
Student::Student() 
    : studentID(""), firstName(""), lastName(""), email(""), 
      phone(""), dateOfBirth(""), enrollmentDate(""), 
      department(""), course(""), gpa(0.0) {
    // Get current date for enrollment
    time_t now = time(0);
    tm* localtm = localtime(&now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y", localtm);
    enrollmentDate = std::string(buffer);
}

// Parameterized Constructor
Student::Student(const std::string& id, const std::string& fname, const std::string& lname,
                 const std::string& email, const std::string& phone, const std::string& dob,
                 const std::string& dept, const std::string& course, double gpa)
    : studentID(id), firstName(fname), lastName(lname), email(email), 
      phone(phone), dateOfBirth(dob), department(dept), course(course), gpa(gpa) {
    time_t now = time(0);
    tm* localtm = localtime(&now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y", localtm);
    enrollmentDate = std::string(buffer);
}

// Getters
std::string Student::getStudentID() const { return studentID; }
std::string Student::getFirstName() const { return firstName; }
std::string Student::getLastName() const { return lastName; }
std::string Student::getEmail() const { return email; }
std::string Student::getPhone() const { return phone; }
std::string Student::getDateOfBirth() const { return dateOfBirth; }
std::string Student::getEnrollmentDate() const { return enrollmentDate; }
std::string Student::getDepartment() const { return department; }
std::string Student::getCourse() const { return course; }
double Student::getGPA() const { return gpa; }

// Setters
void Student::setStudentID(const std::string& id) { studentID = id; }
void Student::setFirstName(const std::string& fname) { firstName = fname; }
void Student::setLastName(const std::string& lname) { lastName = lname; }
void Student::setEmail(const std::string& e) { email = e; }
void Student::setPhone(const std::string& p) { phone = p; }
void Student::setDateOfBirth(const std::string& dob) { dateOfBirth = dob; }
void Student::setEnrollmentDate(const std::string& date) { enrollmentDate = date; }
void Student::setDepartment(const std::string& dept) { department = dept; }
void Student::setCourse(const std::string& c) { course = c; }
void Student::setGPA(double g) { gpa = g; }

// Get full name
std::string Student::getFullName() const {
    return firstName + " " + lastName;
}

// Convert to CSV format
std::string Student::toCSVString() const {
    std::ostringstream oss;
    oss << studentID << "," << firstName << "," << lastName << "," 
        << email << "," << phone << "," << dateOfBirth << "," 
        << enrollmentDate << "," << department << "," << course << "," << gpa;
    return oss.str();
}

// Parse from CSV string
Student Student::fromCSVString(const std::string& csvLine) {
    std::istringstream iss(csvLine);
    std::string id, fname, lname, email, phone, dob, enDate, dept, course, gpaStr;
    
    std::getline(iss, id, ',');
    std::getline(iss, fname, ',');
    std::getline(iss, lname, ',');
    std::getline(iss, email, ',');
    std::getline(iss, phone, ',');
    std::getline(iss, dob, ',');
    std::getline(iss, enDate, ',');
    std::getline(iss, dept, ',');
    std::getline(iss, course, ',');
    std::getline(iss, gpaStr, ',');
    
    double gpa = std::stod(gpaStr);
    Student student(id, fname, lname, email, phone, dob, dept, course, gpa);
    student.setEnrollmentDate(enDate);
    return student;
}

// Display student information
void Student::displayInfo() const {
    std::cout << "\n========== STUDENT INFORMATION ==========\n";
    std::cout << "Student ID:       " << studentID << std::endl;
    std::cout << "Name:             " << getFullName() << std::endl;
    std::cout << "Email:            " << email << std::endl;
    std::cout << "Phone:            " << phone << std::endl;
    std::cout << "Date of Birth:    " << dateOfBirth << std::endl;
    std::cout << "Enrollment Date:  " << enrollmentDate << std::endl;
    std::cout << "Department:       " << department << std::endl;
    std::cout << "Course:           " << course << std::endl;
    std::cout << "GPA:              " << gpa << std::endl;
    std::cout << "=========================================\n" << std::endl;
}
