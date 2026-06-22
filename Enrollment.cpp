#include "Enrollment.h"
#include <iostream>

using namespace std;

Enrollment::Enrollment() {
    StudentID = "";
    SubjectID = "";
    Feedback = "";
    Status = "";
}

Enrollment::Enrollment(std::string StudentID, std::string SubjectID, std::string Feedback, std::string Status) {
    this->StudentID = StudentID;
    this->SubjectID = SubjectID;
    this->Feedback = Feedback;
    this->Status = Status;
}

void Enrollment::insert(const std::string StudentID, const std::vector<std::string>& subjectID) {
    DatabaseConnection db;

    for (size_t i = 0; i < subjectID.size(); ++i) {
        const std::string& subID = subjectID[i];

        // I will enroll the student according to the chosen subject
        string insertQuery = "INSERT INTO enrollment (StudentID, SubjectID) VALUES ('" + StudentID + "', '" + subID + "')";
        db.executeUpdate(insertQuery);

        // I need to update the quota by adding 1
        string updateQuery = "UPDATE subject SET Quota = Quota + 1 WHERE SubjectID = '" + subID + "'";
        db.executeUpdate(updateQuery);
    }
}

bool Enrollment::doFeedback(const std::string& StudentID, const std::string& SubjectID, const std::string& Feedback) {
    DatabaseConnection db;

    // First, I check if the student is actually enrolled in this specific subject
    string query = "SELECT * FROM enrollment WHERE SubjectID = '" + SubjectID + "' AND StudentID = '" + StudentID + "'";
    db.executeQuery(query);

    if (db.res.size() == 1) {
        // If they are enrolled, I proceed to update their feedback
        string updateQuery = "UPDATE enrollment SET Feedback = '" + Feedback + "' WHERE SubjectID = '" + SubjectID + "' AND StudentID = '" + StudentID + "'";
        db.executeUpdate(updateQuery);
        return true;
    }

    return false;
}

std::vector<Enrollment> Enrollment::enrollmentDetails() {
    Enrollment enroll;
    vector<Enrollment> enrollmentList;
    DatabaseConnection db;

    db.executeQuery("SELECT * FROM enrollment");

    for (auto row : db.res) {
        enroll.StudentID = row["StudentID"].c_str();
        enroll.SubjectID = row["SubjectID"].c_str();
        enroll.Status = row["Status"].c_str();

        // I check if there's a feedback to this subject. If null, I assign a default N/A string.
        if (!row["Feedback"].is_null()) {
            enroll.Feedback = row["Feedback"].c_str();
        }
        else {
            enroll.Feedback = "N/A";
        }

        enrollmentList.push_back(enroll);
    }

    return enrollmentList;
}

bool Enrollment::alreadyEnrolled(const std::string& StudentID, const std::string& SubjectID) {
    DatabaseConnection db;
    string query = "SELECT * FROM enrollment WHERE StudentID = '" + StudentID + "' AND SubjectID = '" + SubjectID + "'";

    db.executeQuery(query);

    // I simply return true if my result set has more than 0 rows
    return (db.res.size() > 0);
}

std::string Enrollment::getFeesPeriod(const std::string& StudentID, const std::string& SubjectID) {
    std::string date = "";
    DatabaseConnection db;
    string query = "SELECT FeesPeriod FROM enrollment WHERE StudentID = '" + StudentID + "' AND SubjectID = '" + SubjectID + "'";

    db.executeQuery(query);

    if (db.res.size() == 1) {
        date = db.res[0]["FeesPeriod"].c_str();
    }

    return date;
}

void Enrollment::getFeedback(const std::string& TutorID) {
    std::string name, feedback;
    int totalstudents = 0;
    int age16 = 0;
    int age17 = 0;
    int age;

    DatabaseConnection db;

    // I check if the tutor ID exists first before joining the tables
    string checkTutor = "SELECT * FROM tutor WHERE TutorID = '" + TutorID + "'";
    db.executeQuery(checkTutor);

    if (db.res.size() == 1) {
        string query = "SELECT student.Name, student.Age, enrollment.Feedback FROM student JOIN enrollment ON student.StudentID = enrollment.StudentID WHERE enrollment.SubjectID IN (SELECT SubjectID FROM subject WHERE TutorID = '" + TutorID + "') ORDER BY student.Age ASC";
        db.executeQuery(query);

        if (db.res.size() > 0) {
            std::cout << "--------------------------------------------------------------------------------------------------------------------------------\n";
            std::cout << "|           Name                                 |           Age           |                        Feedback                |\n";
            std::cout << "--------------------------------------------------------------------------------------------------------------------------------\n";

            for (auto row : db.res) {
                name = row["Name"].c_str();
                age = row["Age"].as<int>();

                if (age == 16) {
                    age16++;
                }
                else if (age == 17) {
                    age17++;
                }

                // I grab the feedback, ensuring I handle any nulls
                feedback = row["Feedback"].is_null() ? "N/A" : row["Feedback"].c_str();
                totalstudents++;

                std::cout << "| " << std::setw(47) << std::left << name << "|"
                    << std::setw(25) << std::left << age << "| " << std::setw(50) << std::left << feedback << "|\n";
            }

            std::cout << "--------------------------------------------------------------------------------------------------------------------------------\n";
            std::cout << "\n\nThe total of students (Age 16) enrolled is : " << age16 << "/15";
            std::cout << "\nThe total of students (Age 17) enrolled is : " << age17 << "/15";
            std::cout << "\nThe total of students under guidance is : " << totalstudents << "/15\n";
        }
        else {
            std::cout << "\nYou do not have any feedback.\n\n";
        }
    }
    else {
        std::cout << "\nTutor ID does not exist in the database.\n\n";
    }
}

bool Enrollment::unrollSubject(const std::string& StudentID, const std::string& SubjectID) {
    DatabaseConnection db;
    string query = "SELECT * FROM enrollment WHERE StudentID = '" + StudentID + "' AND SubjectID = '" + SubjectID + "'";

    db.executeQuery(query);

    if (db.res.size() > 0) {
        // I drop the subject record from the enrollment table
        string deleteQuery = "DELETE FROM enrollment WHERE StudentID = '" + StudentID + "' AND SubjectID = '" + SubjectID + "'";
        db.executeUpdate(deleteQuery);

        cout << "\n\nUNROLLMENT PROCESS HAS BEEN SUCCESSFULLY COMPLETED\n\n";

        // I update the quota by reducing it by 1 since the student left
        string updateQuery = "UPDATE subject SET Quota = Quota - 1 WHERE SubjectID = '" + SubjectID + "'";
        db.executeUpdate(updateQuery);

        return true;
    }
    else {
        cout << "\nSubjectID is not in the database.\n";
        return false;
    }
}

void Enrollment::displayEnrolled(const std::string& StudentID) {
    std::string subjectid, subjectname;
    DatabaseConnection db;
    string query = "SELECT e.SubjectID, s.Name FROM enrollment e JOIN subject s ON e.SubjectID = s.SubjectID WHERE e.StudentID = '" + StudentID + "'";

    db.executeQuery(query);

    if (db.res.size() > 0) {
        for (auto row : db.res) {
            subjectid = row["SubjectID"].c_str();
            subjectname = row["Name"].c_str();
            std::cout << "| " << std::setw(24) << std::left << subjectid << "|" << std::setw(41) << std::left << subjectname << "|\n";
        }
    }
}

Enrollment::~Enrollment() {
    // Left empty for RAII handling
}