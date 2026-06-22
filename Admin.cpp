#include "Admin.h"
#include <iostream>

using namespace std;

Admin::Admin() {
    AdminID = "";
    AdminPass = "";
}

Admin::Admin(std::string AdminID, std::string AdminPass) {
    this->AdminID = AdminID;
    this->AdminPass = AdminPass;
}

bool Admin::login() {
    DatabaseConnection db;

    // Build the PostgreSQL query string.
    string query = "SELECT * FROM admin WHERE AdminID = '" + AdminID + "' AND AdminPass = '" + AdminPass + "'";

    // Execute the query using our new wrapper
    db.executeQuery(query);

    // In libpqxx, we check the number of returned rows using .size()
    if (db.res.size() == 1) {

        // Retrieve data from the first row (index 0) and convert to C++ string
        AdminID = db.res[0]["AdminID"].c_str();
        AdminPass = db.res[0]["AdminPass"].c_str();

        // RAII (Resource Acquisition Is Initialization) handles cleanup automatically.
        return true;
    }
    else {
        return false; // Automatically cleans up 'db' here as well
    }
}

Admin::~Admin() {
    // Destructor (Keep empty unless have pointers to delete)
}