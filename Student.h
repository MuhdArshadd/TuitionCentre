#pragma once
#ifndef STUDENT_H
#define STUDENT_H

#include "DatabaseConnection.h"
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>

class Student {
public:
    std::string StudentID, StudentPass, Phone_Number, Name, AdminID, SubjectID, AccountStatus;
    int Age;

    // Constructor methods
    Student();
    Student(std::string StudentID, std::string StudentPass, std::string Name, int Age, std::string Phone_Number, std::string AdminID, std::string SubjectID, std::string AccountStatus);

    // Student functions
    bool login();
    void insert();
    void update();
    bool remove();
    bool deactive();
    bool reactive();
    int setAge();
    bool registeredIC();
    bool registeredPN();

    // Data retrieval functions
    std::vector<Student> listStudent();
    std::vector<Student> listSubjectEnrolled();
    void timeTable();
    std::vector<Student> listSubjectUnpaid();

    // Destructor method
    ~Student();
};
#endif