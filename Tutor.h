#pragma once
#ifndef TUTOR_H
#define TUTOR_H

#include "DatabaseConnection.h"
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>

class Tutor {
public:
    std::string TutorID, SubjectID, AdminID, TutorPass, Name, Phone_Number, Subject_Experties, Available_Tutoring_Date, AccountStatus;

    // Constructor methods
    Tutor();
    Tutor(std::string TutorID, std::string SubjectID, std::string AdminID, std::string TutorPass, std::string Name, std::string Phone_Number, std::string Subject_Experties, std::string Available_Tutoring_Date, std::string AccountStatus);

    // Tutor functions
    bool login();
    void insert();
    bool registeredIC();
    bool registeredPN();
    int setAge();
    void update();
    bool remove();
    bool deactive();
    bool reactive();

    // Data retrieval functions
    std::vector<Tutor> listTutor();
    std::string getName(std::string TutorID);
    std::string getDate(std::string TutorID);

    // Destructor method
    ~Tutor();
};

#endif