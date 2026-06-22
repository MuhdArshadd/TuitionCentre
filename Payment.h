#pragma once
#ifndef PAYMENT_H
#define PAYMENT_H

#include "DatabaseConnection.h"
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <sstream>
#include <cstdlib>
#include <iomanip>
#include <random>

class Payment {
public:
    std::string PaymentID, StudentID, Payment_Date, AdminID;
    int Total_Subject;
    double Total_Fees;

    // Constructors
    Payment();
    Payment(std::string PaymentID, std::string StudentID, int Total_Subject, double Total_Fees, std::string Payment_Date, std::string AdminID);

    // Payment functions
    void insert();
    void update(const std::string subjectsUnpaid);

    // Destructor
    ~Payment();
};
#endif