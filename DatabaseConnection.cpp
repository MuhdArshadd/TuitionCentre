#include "DatabaseConnection.h"
#include <conio.h>

using namespace std;

DatabaseConnection::DatabaseConnection() {
    try {
        // PostgreSQL Connection String
        // Update the password to whatever you set in pgAdmin
        string connectionString = "dbname=TuitionCentre user=postgres password=1234 host=127.0.0.1 port=5432";

        connection = new pqxx::connection(connectionString);

        if (!connection->is_open()) {
            system("cls");
            cout << "Unable to connect to PostgreSQL database.\n";
            _getch();
            exit(0);
        }
    }
    catch (const std::exception& e) {
        logError(e, __FUNCTION__, __LINE__);
        exit(0);
    }
}

DatabaseConnection::~DatabaseConnection() {
    try {
        // FIX 1: Modern libpqxx uses strict RAII. 
        // Deleting the pointer automatically and safely closes the connection.
        if (connection) {
            delete connection;
            connection = nullptr; // Good practice to nullify pointers after deletion
        }
    }
    catch (const std::exception& e) {
        logError(e, __FUNCTION__, __LINE__);
    }
}

// Used for INSERT, UPDATE, DELETE (No results expected)
void DatabaseConnection::executeUpdate(const string& query) {
    try {
        // Create a transactional workspace
        pqxx::work W(*connection);

        // FIX 2: exec0 is deprecated. We just use exec() for everything now.
        W.exec(query);

        // Commit the transaction to save changes
        W.commit();
    }
    catch (const std::exception& e) {
        logError(e, __FUNCTION__, __LINE__);
    }
}

// Used for SELECT statements (Results expected)
void DatabaseConnection::executeQuery(const string& query) {
    try {
        // Create a transactional workspace
        pqxx::work W(*connection);

        // Execute and store the result in our public 'res' object
        res = W.exec(query);

        W.commit();
    }
    catch (const std::exception& e) {
        logError(e, __FUNCTION__, __LINE__);
    }
}

// Centralized error handling keeps your code DRY
void DatabaseConnection::logError(const std::exception& e, const string& functionName, int lineNumber) {
    cout << "\n# ERR: Exception in " << __FILE__;
    cout << " (" << functionName << ") on line " << lineNumber << "\n";
    cout << "# ERR Message: " << e.what() << "\n";
    _getch();
}