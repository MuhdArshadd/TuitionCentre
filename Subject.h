#pragma once
#ifndef SUBJECT_H
#define SUBJECT_H

#include "DatabaseConnection.h"
#include <string>
#include <vector>
#include <iomanip>

class Subject {
public:
    std::string SubjectID, Name, AdminID, TutorID;
    int Quota, Category_Age;
    double Fees;

    // Constructors
    Subject();
    Subject(std::string SubjectID, std::string Name, double Fees, int Quota, int Category_Age, std::string AdminID, std::string TutorID);

    // Core Functions
    void insert();
    void remove();
    bool assignedSubject();

    // Data Retrieval Functions
    std::vector<Subject> listSubject();
    std::string getStatus(std::string StudentID, std::string SubjectID);
    std::string getTutorID(std::string SubjectID);
    std::string getSubjectID(std::string TutorID);
    bool fullSubject(std::string SubjectID);
    int getSubAge(std::string SubjectID);
    std::string getSubName(std::string SubjectID);
    void displaySubject(int age);

    // Destructor
    ~Subject();
};

#endif