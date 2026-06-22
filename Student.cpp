#include "Student.h"
#include <iostream>

using namespace std;

Student::Student() {
    // I initialize all member variables to default states
    StudentID = "";
    StudentPass = "";
    Name = "";
    Age = 0;
    Phone_Number = "";
    AdminID = "";
    SubjectID = "";
    AccountStatus = "";
}

Student::Student(std::string StudentID, std::string StudentPass, std::string Name, int Age, std::string Phone_Number, std::string AdminID, std::string SubjectID, std::string AccountStatus) {
    this->StudentID = StudentID;
    this->StudentPass = StudentPass;
    this->Name = Name;
    this->Age = Age;
    this->Phone_Number = Phone_Number;
    this->AdminID = AdminID;
    this->SubjectID = SubjectID;
    this->AccountStatus = AccountStatus;
}

bool Student::login() {
    DatabaseConnection db;
    // I verify credentials and ensure the account is strictly ACTIVE
    string query = "SELECT * FROM student WHERE StudentID = '" + StudentID + "' AND StudentPass = '" + StudentPass + "' AND AccountStatus = 'ACTIVE'";
    db.executeQuery(query);

    if (db.res.size() == 1) {
        // I map the database result back to my object properties
        StudentID = db.res[0]["StudentID"].c_str();
        StudentPass = db.res[0]["StudentPass"].c_str();
        Name = db.res[0]["Name"].c_str();
        Age = db.res[0]["Age"].as<int>();
        Phone_Number = db.res[0]["Phone_Number"].c_str();
        AdminID = db.res[0]["AdminID"].c_str();
        return true;
    }
    return false; // Automatically cleans up if the login fails
}

void Student::insert() {
    DatabaseConnection db;
    // I safely convert my integer Age to a string for the SQL statement
    string query = "INSERT INTO student (StudentID, StudentPass, Name, Age, Phone_Number, AdminID) VALUES ('" +
        StudentID + "', '" + StudentPass + "', '" + Name + "', " + to_string(Age) + ", '" +
        Phone_Number + "', '" + AdminID + "')";
    db.executeUpdate(query);
}

void Student::update() {
    DatabaseConnection db;
    string query = "UPDATE student SET Name = '" + Name + "', Phone_Number = '" + Phone_Number + "' WHERE StudentID = '" + StudentID + "'";
    db.executeUpdate(query);
}

bool Student::remove() {
    DatabaseConnection db;
    string checkQuery = "SELECT * FROM student WHERE StudentID = '" + StudentID + "'";
    db.executeQuery(checkQuery);

    // If the student exists, I need to cleanly remove them and their dependencies
    if (db.res.size() == 1) {
        // 1. I update the subject quota, removing 1 since the student is dropping the class
        string updateSubjects = "UPDATE subject SET Quota = Quota - 1 WHERE SubjectID IN (SELECT SubjectID FROM enrollment WHERE StudentID = '" + StudentID + "')";
        db.executeUpdate(updateSubjects);

        // 2. I delete their enrollment records to satisfy foreign key constraints
        string deleteEnroll = "DELETE FROM enrollment WHERE StudentID = '" + StudentID + "'";
        db.executeUpdate(deleteEnroll);

        // 3. I finally delete the actual student record
        string deleteStud = "DELETE FROM student WHERE StudentID = '" + StudentID + "'";
        db.executeUpdate(deleteStud);

        return true;
    }
    return false;
}

bool Student::deactive() {
    DatabaseConnection db;
    string checkQuery = "SELECT * FROM student WHERE StudentID = '" + StudentID + "'";
    db.executeQuery(checkQuery);

    if (db.res.size() == 1) {
        // I toggle the account status to DEACTIVATED rather than deleting the data
        string query = "UPDATE student SET AccountStatus = 'DEACTIVATED' WHERE StudentID = '" + StudentID + "'";
        db.executeUpdate(query);
        return true;
    }
    return false;
}

bool Student::reactive() {
    DatabaseConnection db;
    string checkQuery = "SELECT * FROM student WHERE StudentID = '" + StudentID + "'";
    db.executeQuery(checkQuery);

    if (db.res.size() == 1) {
        string query = "UPDATE student SET AccountStatus = 'ACTIVE' WHERE StudentID = '" + StudentID + "'";
        db.executeUpdate(query);
        return true;
    }
    return false;
}

int Student::setAge() {
    // I extract the first two digits of the StudentID to determine the Year of Birth (e.g., 03 -> 2003)
    std::string YOB = StudentID.substr(0, 2);
    int YOBdigit = stoi(YOB);

    // I grab the current system time to calculate their actual current age dynamically
    time_t now = time(0);
    tm localTime;
    localtime_s(&localTime, &now);

    std::stringstream ss;
    ss << std::put_time(&localTime, "%Y-%m-%d");

    std::string todaysDate = ss.str();
    std::string year = todaysDate.substr(2, 2); // Extract the current year (e.g., 24)
    int Year = stoi(year);

    return Year - YOBdigit;
}

bool Student::registeredIC() {
    DatabaseConnection db;
    string query = "SELECT StudentID FROM student WHERE StudentID = '" + StudentID + "'";
    db.executeQuery(query);
    return (db.res.size() == 1);
}

bool Student::registeredPN() {
    DatabaseConnection db;
    string query = "SELECT Phone_Number FROM student WHERE Phone_Number = '" + Phone_Number + "'";
    db.executeQuery(query);
    return (db.res.size() == 1);
}

vector<Student> Student::listStudent() {
    vector<Student> students;
    DatabaseConnection db;
    db.executeQuery("SELECT * FROM student");

    // I iterate over the pgxx result set and build a list of student objects
    for (auto row : db.res) {
        Student student;
        student.StudentID = row["StudentID"].c_str();
        student.StudentPass = row["StudentPass"].c_str();
        student.Name = row["Name"].c_str();
        student.Age = row["Age"].as<int>();
        student.Phone_Number = row["Phone_Number"].c_str();
        student.AccountStatus = row["AccountStatus"].c_str();

        students.push_back(student);
    }
    return students;
}

vector<Student> Student::listSubjectEnrolled() {
    vector<Student> subjects;
    DatabaseConnection db;

    string query = "SELECT SubjectID FROM enrollment WHERE StudentID = '" + StudentID + "'";
    db.executeQuery(query);

    for (auto row : db.res) {
        Student student;
        student.SubjectID = row["SubjectID"].c_str();
        subjects.push_back(student);
    }
    return subjects;
}

void Student::timeTable() {
    DatabaseConnection db;
    // I perform a complex JOIN to grab subject, tutor, and enrollment details in one query
    string query = "SELECT subject.Name AS SubjectName, tutor.Name AS TutorName, tutor.Available_Tutoring_Date, enrollment.Status, enrollment.FeesPeriod FROM enrollment JOIN subject ON enrollment.SubjectID = subject.SubjectID LEFT JOIN tutor ON subject.TutorID = tutor.TutorID WHERE enrollment.StudentID = '" + StudentID + "'";

    db.executeQuery(query);

    if (db.res.size() > 0) {
        for (auto row : db.res) {
            std::string subjectName = row["SubjectName"].c_str();

            // I use ternary operators to safely handle PostgreSQL NULL values from the LEFT JOIN
            std::string tutorName = row["TutorName"].is_null() ? "N/A" : row["TutorName"].c_str();
            std::string tutorDate = row["Available_Tutoring_Date"].is_null() ? "N/A" : row["Available_Tutoring_Date"].c_str();
            std::string enrollmentStatus = row["Status"].is_null() ? "N/A" : row["Status"].c_str();
            std::string feesPeriod = row["FeesPeriod"].is_null() ? "N/A" : row["FeesPeriod"].c_str();

            std::cout << "| " << std::setw(40) << std::left << subjectName
                << "| " << std::setw(24) << std::left << tutorDate
                << "| " << std::setw(24) << std::left << tutorName
                << "| " << std::setw(24) << std::left << enrollmentStatus
                << "| " << std::setw(39) << std::left << feesPeriod << "|\n";
        }
    }
}

vector<Student> Student::listSubjectUnpaid() {
    vector<Student> subjectIDs;
    DatabaseConnection db;

    string query = "SELECT SubjectID FROM enrollment WHERE Status = 'UNPAID' AND StudentID = '" + StudentID + "'";
    db.executeQuery(query);

    for (auto row : db.res) {
        Student sub;
        sub.SubjectID = row["SubjectID"].c_str();
        subjectIDs.push_back(sub);
    }
    return subjectIDs;
}

Student::~Student() {
    // Left empty for RAII handling
}