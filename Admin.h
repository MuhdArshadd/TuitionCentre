#pragma once
#ifndef ADMIN_H
#define ADMIN_H

#include "DatabaseConnection.h"
#include <string>

class Admin {
public:
    std::string AdminID, AdminPass;

    // Constructors
    Admin();
    Admin(std::string AdminID, std::string AdminPass);

    // Admin function
    bool login();

    // Destructor
    ~Admin();
};

#endif