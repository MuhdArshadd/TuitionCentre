#include "Tutor.h"

using namespace std;

Tutor::Tutor() {
    // I initialize all default variables to prevent garbage data
    TutorID = "";
    SubjectID = "";
    AdminID = "";
    TutorPass = "";
    Name = "";
    Phone_Number = "";
    Subject_Experties = "";
    Available_Tutoring_Date = "";
    AccountStatus = "";
}

Tutor::Tutor(std::string TutorID, std::string SubjectID, std::string AdminID, std::string TutorPass, std::string Name, std::string Phone_Number, std::string Subject_Experties, std::string Available_Tutoring_Date, std::string AccountStatus) {
    this->TutorID = TutorID;
    this->SubjectID = SubjectID;
    this->AdminID = AdminID;
    this->TutorPass = TutorPass;
    this->Name = Name;
    this->Phone_Number = Phone_Number;
    this->Subject_Experties = Subject_Experties;
    this->Available_Tutoring_Date = Available_Tutoring_Date;
    this->AccountStatus = AccountStatus;
}

bool Tutor::login() {
    DatabaseConnection db;
    // I verify the tutor's credentials and ensure they are an active employee
    string query = "SELECT * FROM tutor WHERE TutorID = '" + TutorID + "' AND TutorPass = '" + TutorPass + "' AND AccountStatus = 'ACTIVE'";
    db.executeQuery(query);

    if (db.res.size() == 1) {
        // I extract the data natively from the first row of the libpqxx result set
        TutorID = db.res[0]["TutorID"].c_str();
        TutorPass = db.res[0]["TutorPass"].c_str();
        Name = db.res[0]["Name"].c_str();
        Phone_Number = db.res[0]["Phone_Number"].c_str();
        Subject_Experties = db.res[0]["Subject_Experties"].c_str();
        Available_Tutoring_Date = db.res[0]["Available_Tutoring_Date"].c_str();
        return true;
    }
    return false;
}

void Tutor::insert() {
    DatabaseConnection db;

    // I register the new tutor into the database
    string insertQuery = "INSERT INTO tutor (TutorID, AdminID, TutorPass, Name, Phone_Number, Subject_Experties, Available_Tutoring_Date) VALUES ('" +
        TutorID + "', '" + AdminID + "', '" + TutorPass + "', '" + Name + "', '" +
        Phone_Number + "', '" + Subject_Experties + "', '" + Available_Tutoring_Date + "')";
    db.executeUpdate(insertQuery);

    // I immediately assign the new tutor to their chosen subject expertise
    string updateSubject = "UPDATE subject SET TutorID = '" + TutorID + "' WHERE Name = '" + Subject_Experties + "'";
    db.executeUpdate(updateSubject);
}

bool Tutor::registeredIC() {
    DatabaseConnection db;
    string query = "SELECT TutorID FROM tutor WHERE TutorID = '" + TutorID + "'";
    db.executeQuery(query);
    return (db.res.size() == 1);
}

bool Tutor::registeredPN() {
    DatabaseConnection db;
    string query = "SELECT Phone_Number FROM tutor WHERE Phone_Number = '" + Phone_Number + "'";
    db.executeQuery(query);
    return (db.res.size() == 1);
}

int Tutor::setAge() {
    // I slice the first two characters of the IC to calculate the tutor's year of birth
    std::string YOB = TutorID.substr(0, 2);
    int YOBdigit = stoi(YOB);

    // I dynamically fetch the current system time
    time_t now = time(0);
    tm localTime;
    localtime_s(&localTime, &now);

    std::stringstream ss;
    ss << std::put_time(&localTime, "%Y-%m-%d");

    std::string todaysDate = ss.str();
    std::string year = todaysDate.substr(2, 2); // Extract current year suffix
    int Year = stoi(year);

    // I calculate age based on standard century boundaries
    if (YOBdigit >= 64) {
        return YOBdigit - Year;
    }
    else {
        return Year - YOBdigit;
    }
}

void Tutor::update() {
    DatabaseConnection db;
    string query = "UPDATE tutor SET Name = '" + Name + "', Phone_Number = '" + Phone_Number +
        "', Subject_Experties = '" + Subject_Experties + "', Available_Tutoring_Date = '" +
        Available_Tutoring_Date + "' WHERE TutorID = '" + TutorID + "'";
    db.executeUpdate(query);
}

bool Tutor::remove() {
    DatabaseConnection db;
    string checkQuery = "SELECT * FROM tutor WHERE TutorID = '" + TutorID + "'";
    db.executeQuery(checkQuery);

    if (db.res.size() > 0) {
        // First, I decouple the tutor from their assigned subjects to prevent FK constraint violations
        string decoupleQuery = "UPDATE subject SET TutorID = NULL WHERE TutorID = '" + TutorID + "'";
        db.executeUpdate(decoupleQuery);

        // Next, I safely delete the tutor's record
        string deleteQuery = "DELETE FROM tutor WHERE TutorID = '" + TutorID + "'";
        db.executeUpdate(deleteQuery);

        return true;
    }
    return false;
}

bool Tutor::deactive() {
    DatabaseConnection db;
    string checkQuery = "SELECT * FROM tutor WHERE TutorID = '" + TutorID + "'";
    db.executeQuery(checkQuery);

    if (db.res.size() > 0) {
        // I toggle the account status instead of hard-deleting the record
        string query = "UPDATE tutor SET AccountStatus = 'DEACTIVATED' WHERE TutorID = '" + TutorID + "'";
        db.executeUpdate(query);
        return true;
    }
    return false;
}

bool Tutor::reactive() {
    DatabaseConnection db;
    string checkQuery = "SELECT * FROM tutor WHERE TutorID = '" + TutorID + "'";
    db.executeQuery(checkQuery);

    if (db.res.size() > 0) {
        string query = "UPDATE tutor SET AccountStatus = 'ACTIVE' WHERE TutorID = '" + TutorID + "'";
        db.executeUpdate(query);
        return true;
    }
    return false;
}

std::vector<Tutor> Tutor::listTutor() {
    vector<Tutor> tutors;
    DatabaseConnection db;
    db.executeQuery("SELECT * FROM tutor");

    // I iterate through the dataset, construct Tutor objects, and push them to the vector
    for (auto row : db.res) {
        Tutor tutor;
        tutor.TutorID = row["TutorID"].c_str();
        tutor.Name = row["Name"].c_str();
        tutor.Subject_Experties = row["Subject_Experties"].c_str();
        tutor.Phone_Number = row["Phone_Number"].c_str();
        tutor.Available_Tutoring_Date = row["Available_Tutoring_Date"].c_str();
        tutor.AccountStatus = row["AccountStatus"].c_str();

        tutors.push_back(tutor);
    }
    return tutors;
}

std::string Tutor::getName(std::string TutorID) {
    std::string name = "NONE";

    // I handle edge cases where subjects haven't been assigned a tutor yet
    if (TutorID != "NONE") {
        DatabaseConnection db;
        string query = "SELECT Name FROM tutor WHERE TutorID = '" + TutorID + "'";
        db.executeQuery(query);

        if (db.res.size() == 1) {
            name = db.res[0]["Name"].c_str();
        }
    }
    return name;
}

std::string Tutor::getDate(std::string TutorID) {
    std::string date = "N/A";

    if (TutorID != "NONE") {
        DatabaseConnection db;
        string query = "SELECT Available_Tutoring_Date FROM tutor WHERE TutorID = '" + TutorID + "'";
        db.executeQuery(query);

        if (db.res.size() == 1) {
            date = db.res[0]["Available_Tutoring_Date"].c_str();
        }
    }
    return date;
}

Tutor::~Tutor() {
    // Left empty for RAII handling
}