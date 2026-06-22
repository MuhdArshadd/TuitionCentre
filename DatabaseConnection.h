#pragma once
#ifndef DatabaseConnection_H
#define DatabaseConnection_H

#include <pqxx/pqxx>
#include <string>
#include <iostream>

class DatabaseConnection {
private:
    // PostgreSQL connection object
    pqxx::connection* connection;

    // Helper to log errors cleanly
    void logError(const std::exception& e, const std::string& functionName, int lineNumber);

public:
    // Holds the data returned from the database
    pqxx::result res;

    DatabaseConnection();
    ~DatabaseConnection();

    // Standard queries (No parameters)
    void executeUpdate(const std::string& query); // For INSERT, UPDATE, DELETE
    void executeQuery(const std::string& query);  // For SELECT
};

#endif // !DatabaseConnection