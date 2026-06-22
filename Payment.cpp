#include "Payment.h"

using namespace std;

Payment::Payment() {
    // I initialize my default variables
    PaymentID = "";
    StudentID = "";
    Total_Subject = 0;
    Total_Fees = 0.0;
    Payment_Date = "";
    AdminID = "";
}

Payment::Payment(std::string PaymentID, std::string StudentID, int Total_Subject, double Total_Fees, std::string Payment_Date, std::string AdminID) {
    this->PaymentID = PaymentID;
    this->StudentID = StudentID;
    this->Total_Subject = Total_Subject;
    this->Total_Fees = Total_Fees;
    this->Payment_Date = Payment_Date;
    this->AdminID = AdminID;
}

void Payment::insert() {
    DatabaseConnection db;

    // I build the insert query string, converting numeric types to strings safely.
    // PaymentID is a SERIAL type in PostgreSQL, so I omit it to let the database auto-increment it.
    // Payment_Date defaults to CURRENT_DATE in the database, so I omit it here for new payments.
    string query = "INSERT INTO payment (StudentID, Total_Subject, Total_Fees, AdminID) VALUES ('" +
        StudentID + "', " +
        to_string(Total_Subject) + ", " +
        to_string(Total_Fees) + ", '" +
        AdminID + "')";

    // I execute the query using my transactional wrapper
    db.executeUpdate(query);

    // NOTE: C++ RAII automatically cleans up the 'db' object here, no manual destructor needed.
}

void Payment::update(const std::string subjectsUnpaid) {
    DatabaseConnection db;

    // I update the student's enrollment status to PAID for this specific subject
    string query = "UPDATE enrollment SET Status = 'PAID' WHERE StudentID = '" + StudentID + "' AND SubjectID = '" + subjectsUnpaid + "'";

    db.executeUpdate(query);
}

Payment::~Payment() {
    // Left empty for RAII handling
}