#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class ConnectionPool {
private:
    std::string p_sPoolName;
    int p_iMaxConnections;
    int p_iActiveConnections;

public:
    ConnectionPool(const std::string& sName, int iMaxConn)
        : p_sPoolName(sName), p_iMaxConnections(iMaxConn), p_iActiveConnections(0) {
        std::cout << "ConnectionPool '" << p_sPoolName
                  << "' created (max: " << p_iMaxConnections << ")" << std::endl;
    }

    ~ConnectionPool() {
        std::cout << "ConnectionPool '" << p_sPoolName << "' destroyed" << std::endl;
    }

    bool bAcquireConnection() {
        if (p_iActiveConnections < p_iMaxConnections) {
            ++p_iActiveConnections;
            std::cout << "Connection acquired from " << p_sPoolName
                      << " (" << p_iActiveConnections << "/" << p_iMaxConnections << " active)" << std::endl;
            return true;
        }
        std::cout << "No connections available in " << p_sPoolName << std::endl;
        return false;
    }

    void vReleaseConnection() {
        if (p_iActiveConnections > 0) {
            --p_iActiveConnections;
            std::cout << "Connection released to " << p_sPoolName
                      << " (" << p_iActiveConnections << "/" << p_iMaxConnections << " active)" << std::endl;
        }
    }

    void vDisplayStatus() const {
        std::cout << "Pool: " << p_sPoolName
                  << " | Active: " << p_iActiveConnections << "/" << p_iMaxConnections << std::endl;
    }

    std::string sGetName() const { return p_sPoolName; }
};

// enable_shared_from_this lets vAddChild hand out a weak_ptr to *this
class ServiceComponent : public std::enable_shared_from_this<ServiceComponent> {
private:
    std::string p_sComponentName;
    std::shared_ptr<ConnectionPool> p_pPool;
    std::weak_ptr<ServiceComponent> p_pParent; // weak_ptr avoids reference cycle
    std::vector<std::shared_ptr<ServiceComponent>> p_vecChildren;

public:
    ServiceComponent(const std::string& sName, std::shared_ptr<ConnectionPool> pConnectionPool)
        : p_sComponentName(sName), p_pPool(std::move(pConnectionPool)) {
        if (!p_pPool) {
            throw std::invalid_argument("ServiceComponent requires a valid ConnectionPool");
        }
        std::cout << "ServiceComponent '" << p_sComponentName << "' created" << std::endl;
    }

    ~ServiceComponent() {
        std::cout << "ServiceComponent '" << p_sComponentName << "' destroyed" << std::endl;
    }

    void vAddChild(const std::shared_ptr<ServiceComponent>& pChild) {
        pChild->p_pParent = shared_from_this();
        p_vecChildren.push_back(pChild);
    }

    bool bAcquireConnection() { return p_pPool->bAcquireConnection(); }
    void vReleaseConnection() { p_pPool->vReleaseConnection(); }

    void vDisplayParent() const {
        if (const auto pParentLock = p_pParent.lock()) {
            std::cout << p_sComponentName << "'s parent: " << pParentLock->p_sComponentName << std::endl;
        } else {
            std::cout << p_sComponentName << " has no parent" << std::endl;
        }
    }

    void vDisplayHierarchy(unsigned int uDepth = 0) const {
        std::cout << std::string(uDepth * 2, ' ')
                  << p_sComponentName << " (pool: " << p_pPool->sGetName() << ")" << std::endl;
        for (const auto& pChild : p_vecChildren) {
            pChild->vDisplayHierarchy(uDepth + 1);
        }
    }
};

int main() {
    std::cout << "=== Shared Connection Pool (std::shared_ptr & std::weak_ptr) ===" << std::endl;

    auto pPool = std::make_shared<ConnectionPool>("MainPool", 3);
    auto pApplication = std::make_shared<ServiceComponent>("Application", pPool);
    auto pAuth = std::make_shared<ServiceComponent>("Authentication", pPool);
    auto pDatabase = std::make_shared<ServiceComponent>("Database", pPool);

    pApplication->vAddChild(pAuth);
    pApplication->vAddChild(pDatabase);

    std::map<std::string, std::shared_ptr<ServiceComponent>> mapComponents;
    mapComponents.emplace("application", pApplication);
    mapComponents.emplace("authentication", pAuth);
    mapComponents.emplace("database", pDatabase);

    std::cout << "\n--- Service Hierarchy ---\n";
    pApplication->vDisplayHierarchy();
    pAuth->vDisplayParent();

    std::cout << "\n--- Reference Counts ---\n";
    std::cout << "Pool owners:        " << pPool.use_count() << std::endl;
    std::cout << "Application owners: " << pApplication.use_count() << std::endl;

    std::cout << "\n--- Pool Operations ---\n";
    pAuth->bAcquireConnection();
    pDatabase->bAcquireConnection();
    pPool->vDisplayStatus();
    pAuth->vReleaseConnection();
    pDatabase->vReleaseConnection();
    pPool->vDisplayStatus();

    std::cout << "\n--- Releasing Owners ---\n";
    mapComponents.clear();
    pAuth.reset();
    pDatabase.reset();
    pApplication.reset();
    pPool.reset();

    std::cout << "All shared owners released cleanly." << std::endl;
    return 0;
}
