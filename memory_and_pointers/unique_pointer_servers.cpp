#include <iostream>
#include <memory>
#include <string>
#include <vector>

class ServerConfig {
private:
    std::string p_sServerName;
    int p_iPort;
    std::string p_sEnvironment;

public:
    ServerConfig(const std::string& sName, int iPort, const std::string& sEnv)
        : p_sServerName(sName), p_iPort(iPort), p_sEnvironment(sEnv) {
        std::cout << "ServerConfig created: " << p_sServerName << " (port " << p_iPort << ")" << std::endl;
    }

    ~ServerConfig() {
        std::cout << "ServerConfig destroyed: " << p_sServerName << std::endl;
    }

    void vDisplayInfo() const {
        std::cout << "Server: " << p_sServerName
                  << " | Port: " << p_iPort
                  << " | Environment: " << p_sEnvironment << std::endl;
    }

    std::string sGetName() const { return p_sServerName; }
    int iGetPort() const { return p_iPort; }
};

class ServerManager {
private:
    std::vector<std::unique_ptr<ServerConfig>> p_vecServers;
    std::string p_sManagerId;

public:
    explicit ServerManager(const std::string& sId) : p_sManagerId(sId) {
        std::cout << "ServerManager " << p_sManagerId << " created" << std::endl;
    }

    ~ServerManager() {
        std::cout << "ServerManager " << p_sManagerId << " destroyed" << std::endl;
        for (const auto& pServer : p_vecServers) {
            std::cout << "  (cleaning up " << pServer->sGetName() << ")" << std::endl;
        }
    }

    void vTakeOwnership(std::unique_ptr<ServerConfig> pServerConfig) {
        if (!pServerConfig) {
            return;
        }
        std::string sName = pServerConfig->sGetName();
        p_vecServers.push_back(std::move(pServerConfig));
        std::cout << "Manager " << p_sManagerId << " took ownership of " << sName << std::endl;
    }

    std::unique_ptr<ServerConfig> pTransferOwnership() {
        if (p_vecServers.empty()) {
            std::cout << "No configuration to transfer from " << p_sManagerId << std::endl;
            return nullptr;
        }

        std::string sName = p_vecServers.back()->sGetName();
        std::cout << "Manager " << p_sManagerId << " transferring " << sName << std::endl;

        // move out before pop_back invalidates back()
        auto pTransferred = std::move(p_vecServers.back());
        p_vecServers.pop_back();
        return pTransferred;
    }

    void vManageServers() const {
        if (p_vecServers.empty()) {
            std::cout << "Manager " << p_sManagerId << " has no active servers." << std::endl;
            return;
        }

        std::cout << "Manager " << p_sManagerId << " managing:\n";
        for (const auto& pServer : p_vecServers) {
            pServer->vDisplayInfo();
        }
    }
};

std::unique_ptr<ServerConfig> pCreateServerConfig(const std::string& sName, int iPort, const std::string& sEnv) {
    return std::make_unique<ServerConfig>(sName, iPort, sEnv);
}

int main() {
    std::cout << "=== Cloud Server Management (std::unique_ptr) ===" << std::endl;

    std::cout << "\n--- Creating Server Configurations ---\n";
    auto pWebConfig = pCreateServerConfig("WebServer-01", 8080, "Production");
    auto pDbConfig = pCreateServerConfig("DatabaseServer-01", 5432, "Production");

    std::vector<std::unique_ptr<ServerConfig>> vecStandbyConfigs;
    vecStandbyConfigs.push_back(pCreateServerConfig("CacheServer-01", 6379, "Production"));
    vecStandbyConfigs.push_back(pCreateServerConfig("APIServer-01", 3000, "Production"));

    std::cout << "\n--- Standby Configurations ---\n";
    for (const auto& pConfig : vecStandbyConfigs) {
        if (pConfig) {
            pConfig->vDisplayInfo();
        }
    }

    std::cout << "\n--- Assigning Ownership to Managers ---\n";
    ServerManager webManager("WEB-MGR-001");
    ServerManager dbManager("DB-MGR-001");

    webManager.vTakeOwnership(std::move(pWebConfig));
    dbManager.vTakeOwnership(std::move(pDbConfig));

    std::cout << "Original pWebConfig after move: " << (pWebConfig ? "valid" : "null") << std::endl;
    std::cout << "Original pDbConfig after move:  " << (pDbConfig ? "valid" : "null") << std::endl;

    std::cout << "\n--- Active Servers ---\n";
    webManager.vManageServers();
    dbManager.vManageServers();

    std::cout << "\n--- Transferring Ownership ---\n";
    auto pTransferred = webManager.pTransferOwnership();
    webManager.vManageServers();
    if (pTransferred) {
        std::cout << "Transferred config details:\n";
        pTransferred->vDisplayInfo();
    }

    std::cout << "\n--- Automatic Cleanup on Exit ---\n";
    return 0;
}
