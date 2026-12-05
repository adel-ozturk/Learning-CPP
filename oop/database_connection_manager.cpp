#include <iostream>
#include <string>

class DatabaseConnection {
private:
    std::string p_sConnectionString;
    std::string p_sDatabaseName;
    bool p_bIsConnected;
    int p_iConnectionId;
    static int s_iNextId;

    bool bEstablishConnection() {
        std::cout << "Establishing connection [ID: " << p_iConnectionId
                  << "] to " << p_sDatabaseName << " (" << p_sConnectionString << ")..." << std::endl;
        p_bIsConnected = true;
        return true;
    }

    void vCloseConnection() {
        if (p_bIsConnected) {
            std::cout << "Closing database connection [ID: " << p_iConnectionId << "]" << std::endl;
            p_bIsConnected = false;
        }
    }

public:
    DatabaseConnection()
        : p_sConnectionString("localhost:5432"),
          p_sDatabaseName("default_db"),
          p_bIsConnected(false),
          p_iConnectionId(++s_iNextId) {
        std::cout << "Creating default database connection [ID: " << p_iConnectionId << "]" << std::endl;
        bEstablishConnection();
    }

    DatabaseConnection(const std::string& sConnStr, const std::string& sDbName)
        : p_sConnectionString(sConnStr),
          p_sDatabaseName(sDbName),
          p_bIsConnected(false),
          p_iConnectionId(++s_iNextId) {
        std::cout << "Creating database connection [ID: " << p_iConnectionId
                  << "] to " << p_sDatabaseName << std::endl;
        bEstablishConnection();
    }

    DatabaseConnection(const DatabaseConnection& other)
        : p_sConnectionString(other.p_sConnectionString),
          p_sDatabaseName(other.p_sDatabaseName + "_copy"),
          p_bIsConnected(false),
          p_iConnectionId(++s_iNextId) {
        std::cout << "Copying database connection [ID: " << p_iConnectionId
                  << "] from connection " << other.p_iConnectionId << std::endl;
        bEstablishConnection();
    }

    DatabaseConnection& operator=(const DatabaseConnection& other) {
        if (this != &other) {
            vCloseConnection();
            p_sConnectionString = other.p_sConnectionString;
            p_sDatabaseName = other.p_sDatabaseName + "_reassigned";
            bEstablishConnection();
        }
        return *this;
    }

    ~DatabaseConnection() {
        std::cout << "Destroying database connection [ID: " << p_iConnectionId << "]" << std::endl;
        vCloseConnection();
    }

    void vExecuteQuery(const std::string& sQuery) const {
        if (p_bIsConnected) {
            std::cout << "[ID: " << p_iConnectionId << "] Executing on " << p_sDatabaseName
                      << ": " << sQuery << std::endl;
        } else {
            std::cout << "Cannot execute - connection [ID: " << p_iConnectionId << "] is closed." << std::endl;
        }
    }

    bool bGetConnectionStatus() const { return p_bIsConnected; }
    int iGetId() const { return p_iConnectionId; }
};

int DatabaseConnection::s_iNextId = 0;

int main() {
    std::cout << "=== Database Connection Manager ===" << std::endl;

    // 1. Default constructor
    DatabaseConnection defaultDb;
    std::cout << "Default DB ID: " << defaultDb.iGetId()
              << ", connected: " << (defaultDb.bGetConnectionStatus() ? "yes" : "no") << std::endl;
    defaultDb.vExecuteQuery("SELECT * FROM users;");

    // 2. Parameterized constructor
    std::cout << std::endl;
    DatabaseConnection mainDb("192.168.1.10:5432", "StdSQL");
    std::cout << "Main DB ID: " << mainDb.iGetId() << std::endl;
    mainDb.vExecuteQuery("INSERT INTO logs VALUES ('startup');");

    // 3. Copy constructor inside nested scope
    std::cout << std::endl;
    {
        DatabaseConnection backupDb = mainDb;
        backupDb.vExecuteQuery("SELECT COUNT(*) FROM logs;");
        std::cout << "--- Leaving nested scope ---" << std::endl;
    }

    // 4. Copy assignment operator
    std::cout << std::endl;
    defaultDb = mainDb;
    defaultDb.vExecuteQuery("SELECT version();");

    std::cout << "\n=== Exiting Program ===" << std::endl;
    return 0;
}
