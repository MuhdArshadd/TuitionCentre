#include "Subject.h"
#include <iostream>

using namespace std;

Subject::Subject() {
    // I initialize all variables to prevent garbage data
    SubjectID = "";
    Name = "";
    AdminID = "";
    Fees = 0.0;
    Quota = 0;
    TutorID = "";
    Category_Age = 0;
}

Subject::Subject(std::string SubjectID, std::string Name, double Fees, int Quota, int Category_Age, std::string AdminID, std::string TutorID) {
    this->SubjectID = SubjectID;
    this->Name = Name;
    this->AdminID = AdminID;
    this->Fees = Fees;
    this->Quota = Quota;
    this->Category_Age = Category_Age;
    this->TutorID = TutorID;
}

void Subject::insert() {
    DatabaseConnection db;

    // I handle cases where a subject is created before a tutor is hired
    string formattedTutor = TutorID.empty() ? "NULL" : "'" + TutorID + "'";

    string query = "INSERT INTO subject (SubjectID, Name, Fees, Quota, Category_Age, AdminID, TutorID) VALUES ('" +
        SubjectID + "', '" + Name + "', " + to_string(Fees) + ", " +
        to_string(Quota) + ", " + to_string(Category_Age) + ", '" +
        AdminID + "', " + formattedTutor + ")";

    db.executeUpdate(query);
}

void Subject::remove() {
    DatabaseConnection db;
    string name = "";

    // Step 1: I verify the subject exists and save its name for later checks
    string checkQuery = "SELECT Name FROM subject WHERE SubjectID = '" + SubjectID + "'";
    db.executeQuery(checkQuery);

    if (db.res.size() == 1) {
        name = db.res[0]["Name"].c_str();

        // Step 2: Delete associated enrollments (Foreign Key constraint)
        string deleteEnroll = "DELETE FROM enrollment WHERE SubjectID = '" + SubjectID + "'";
        db.executeUpdate(deleteEnroll);

        // Step 3: Delete the actual subject
        string deleteSub = "DELETE FROM subject WHERE SubjectID = '" + SubjectID + "'";
        db.executeUpdate(deleteSub);

        cout << "\n\nSUBJECT HAS BEEN SUCCESSFULLY REMOVED\n\n";

        // Step 4: Check if any other subjects share this same 'Name'
        string countQuery = "SELECT COUNT(Name) AS COUNTER FROM subject WHERE Name = '" + name + "'";
        db.executeQuery(countQuery);

        int count = db.res[0]["COUNTER"].as<int>();

        // Step 5: If no other subjects exist with this name, I decouple the tutor
        if (count == 0) {
            string updateTutor = "UPDATE tutor SET Subject_Experties = 'NONE' WHERE TutorID IN (SELECT TutorID FROM subject WHERE SubjectID = '" + SubjectID + "')";
            db.executeUpdate(updateTutor);
        }
    }
    else {
        cout << "\nSubject ID entered does not exist in the database.\n";
    }
}

bool Subject::assignedSubject() {
    DatabaseConnection db;
    // I check if there is an unassigned subject matching this name
    string query = "SELECT Name FROM subject WHERE TutorID IS NULL AND Name = '" + Name + "'";
    db.executeQuery(query);

    return (db.res.size() > 0);
}

std::vector<Subject> Subject::listSubject() {
    vector<Subject> subjects;
    DatabaseConnection db;

    db.executeQuery("SELECT * FROM subject");

    for (auto row : db.res) {
        Subject subject;
        subject.SubjectID = row["SubjectID"].c_str();
        subject.Name = row["Name"].c_str();
        subject.Fees = row["Fees"].as<double>();
        subject.Quota = row["Quota"].as<int>();
        subject.Category_Age = row["Category_Age"].as<int>();

        // Safe NULL handling for TutorID
        subject.TutorID = row["TutorID"].is_null() ? "NONE" : row["TutorID"].c_str();

        subjects.push_back(subject);
    }
    return subjects;
}

std::string Subject::getStatus(std::string StudentID, std::string SubjectID) {
    DatabaseConnection db;
    string status = "";

    string query = "SELECT Status FROM enrollment WHERE StudentID = '" + StudentID + "' AND SubjectID = '" + SubjectID + "'";
    db.executeQuery(query);

    if (db.res.size() == 1) {
        status = db.res[0]["Status"].c_str();
    }
    return status;
}

std::string Subject::getTutorID(std::string SubjectID) {
    DatabaseConnection db;
    string id = "NONE";

    string query = "SELECT TutorID FROM subject WHERE SubjectID = '" + SubjectID + "'";
    db.executeQuery(query);

    if (db.res.size() == 1 && !db.res[0]["TutorID"].is_null()) {
        id = db.res[0]["TutorID"].c_str();
    }
    return id;
}

std::string Subject::getSubjectID(std::string TutorID) {
    DatabaseConnection db;
    string id = "NONE";

    string query = "SELECT SubjectID FROM subject WHERE TutorID = '" + TutorID + "'";
    db.executeQuery(query);

    if (db.res.size() == 1) {
        id = db.res[0]["SubjectID"].c_str();
    }
    return id;
}

bool Subject::fullSubject(std::string SubjectID) {
    DatabaseConnection db;
    int quota = 0;

    string query = "SELECT Quota FROM subject WHERE SubjectID = '" + SubjectID + "'";
    db.executeQuery(query);

    if (db.res.size() == 1) {
        quota = db.res[0]["Quota"].as<int>();
    }

    return (quota >= 15);
}

int Subject::getSubAge(std::string SubjectID) {
    DatabaseConnection db;
    int age = 0;

    string query = "SELECT Category_Age FROM subject WHERE SubjectID = '" + SubjectID + "'";
    db.executeQuery(query);

    if (db.res.size() == 1) {
        age = db.res[0]["Category_Age"].as<int>();
    }
    return age;
}

std::string Subject::getSubName(std::string SubjectID) {
    DatabaseConnection db;
    string name = "";

    string query = "SELECT Name FROM subject WHERE SubjectID = '" + SubjectID + "'";
    db.executeQuery(query);

    if (db.res.size() == 1) {
        name = db.res[0]["Name"].c_str();
    }
    return name;
}

void Subject::displaySubject(int age) {
    DatabaseConnection db;

    // Using a JOIN to fetch data safely. Note: We use LEFT JOIN in case a subject has no tutor yet.
    string query = "SELECT subject.SubjectID, subject.Name AS SubjectName, subject.Fees, subject.Quota, tutor.Name AS TutorName, tutor.Available_Tutoring_Date FROM subject LEFT JOIN tutor ON subject.TutorID = tutor.TutorID WHERE subject.Category_Age = " + to_string(age);
    db.executeQuery(query);

    system("cls");
    std::cout << "LIST OF SUBJECT(S)\n*******************************\nList of all subjects offered for student age: " << age << "\n\n\n";
    std::cout << "---------------------------------------------------------------------------------------------------------------------------------------\n";
    std::cout << "|" << std::setw(15) << std::left << "SubjectID"
        << "|" << std::setw(25) << std::left << "Name"
        << "|" << std::setw(15) << std::left << "Fees(RM)"
        << "|" << std::setw(18) << std::left << "Quota Left"
        << "|" << std::setw(35) << std::left << "Tutor Name"
        << "|" << std::setw(20) << std::left << "Lesson Date" << "|\n";
    std::cout << "---------------------------------------------------------------------------------------------------------------------------------------\n";

    for (auto row : db.res) {
        std::string subjectid = row["SubjectID"].c_str();
        std::string subname = row["SubjectName"].c_str();
        double fees = row["Fees"].as<double>();
        int quota = row["Quota"].as<int>();

        // Handle NULLs safely since we used a LEFT JOIN
        std::string tutorname = row["TutorName"].is_null() ? "TBA" : row["TutorName"].c_str();
        std::string tutordate = row["Available_Tutoring_Date"].is_null() ? "TBA" : row["Available_Tutoring_Date"].c_str();

        std::string displayQuota = (quota >= 15) ? "<<FULL>>" : to_string(15 - quota);

        std::cout << "|" << std::setw(15) << std::left << subjectid
            << "|" << std::setw(25) << std::left << subname
            << "|" << std::setw(15) << std::left << std::fixed << std::setprecision(2) << fees
            << "|" << std::setw(18) << std::left << displayQuota
            << "|" << std::setw(35) << std::left << tutorname
            << "|" << std::setw(20) << std::left << tutordate << "|\n";
    }
    std::cout << "---------------------------------------------------------------------------------------------------------------------------------------\n";
}

Subject::~Subject() {
    // Left empty for RAII handling
}