#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Unprotected version for comparison (public members allow arbitrary mutation)
class InsecureAccount {
public:
    std::string sAccountNumber;
    std::string sOwnerName;
    double dBalance = 0.0;
    std::string sAccountType;
    bool bIsActive = true;

    void vDisplayAccount() const {
        std::cout << "Account: " << sAccountNumber << " | Owner: " << sOwnerName
                  << " | Balance: $" << std::fixed << std::setprecision(2) << dBalance << std::endl;
    }
};

class SecureAccount {
private:
    std::string p_sAccountNumber;
    std::string p_sOwnerName;
    std::string p_sAccountType;
    double p_dBalance;
    bool p_bIsActive;
    std::vector<std::string> p_vecTransactionHistory;

    static std::string sFormatMoney(double dAmount) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << dAmount;
        return oss.str();
    }

    void vLogTransaction(const std::string& sEntry) {
        p_vecTransactionHistory.push_back(sEntry);
        if (p_vecTransactionHistory.size() > 50) {
            p_vecTransactionHistory.erase(p_vecTransactionHistory.begin());
        }
    }

public:
    SecureAccount(const std::string& sAccNum, const std::string& sOwner,
                  const std::string& sType, double dInitialBalance = 0.0)
        : p_sAccountNumber(sAccNum),
          p_sOwnerName(sOwner),
          p_sAccountType(sType),
          p_dBalance(dInitialBalance),
          p_bIsActive(true) {
        if (sAccNum.empty() || sOwner.empty()) {
            throw std::invalid_argument("Account number and owner name cannot be empty");
        }
        if (p_dBalance < 0.0) {
            p_dBalance = 0.0;
            std::cout << "Warning: Negative initial balance reset to $0.00" << std::endl;
        }
        vLogTransaction("Account opened with initial balance: $" + sFormatMoney(p_dBalance));
    }

    std::string sGetAccountNumber() const { return p_sAccountNumber; }
    std::string sGetOwnerName() const { return p_sOwnerName; }
    double dGetBalance() const { return p_dBalance; }
    std::string sGetAccountType() const { return p_sAccountType; }
    bool bIsActive() const { return p_bIsActive; }

    bool bDeposit(double dAmount) {
        if (!p_bIsActive) {
            std::cout << "Error: Cannot deposit to inactive account." << std::endl;
            return false;
        }
        if (dAmount <= 0.0) {
            std::cout << "Error: Deposit amount must be positive." << std::endl;
            return false;
        }
        if (dAmount > 50000.0) {
            std::cout << "Error: Deposit exceeds daily limit of $50,000." << std::endl;
            return false;
        }

        p_dBalance += dAmount;
        vLogTransaction("Deposit: +$" + sFormatMoney(dAmount));
        std::cout << "Deposited $" << sFormatMoney(dAmount)
                  << ". New balance: $" << sFormatMoney(p_dBalance) << std::endl;
        return true;
    }

    bool bWithdraw(double dAmount) {
        if (!p_bIsActive) {
            std::cout << "Error: Cannot withdraw from inactive account." << std::endl;
            return false;
        }
        if (dAmount <= 0.0) {
            std::cout << "Error: Withdrawal amount must be positive." << std::endl;
            return false;
        }
        if (dAmount > p_dBalance) {
            std::cout << "Error: Insufficient funds (balance: $" << sFormatMoney(p_dBalance) << ")." << std::endl;
            return false;
        }
        if (dAmount > 10000.0) {
            std::cout << "Error: Withdrawal exceeds daily limit of $10,000." << std::endl;
            return false;
        }

        p_dBalance -= dAmount;
        vLogTransaction("Withdrawal: -$" + sFormatMoney(dAmount));
        std::cout << "Withdrew $" << sFormatMoney(dAmount)
                  << ". New balance: $" << sFormatMoney(p_dBalance) << std::endl;
        return true;
    }

    void vSetAccountStatus(bool bStatus) {
        p_bIsActive = bStatus;
        vLogTransaction(bStatus ? "Account activated" : "Account deactivated");
        std::cout << "Account " << (bStatus ? "activated" : "deactivated") << std::endl;
    }

    void vDisplayAccount() const {
        std::cout << "=== Account Information ===\n"
                  << "Account Number: " << p_sAccountNumber << "\n"
                  << "Owner:          " << p_sOwnerName << "\n"
                  << "Type:           " << p_sAccountType << "\n"
                  << "Balance:        $" << sFormatMoney(p_dBalance) << "\n"
                  << "Status:         " << (p_bIsActive ? "Active" : "Inactive") << "\n"
                  << "Transactions:   " << p_vecTransactionHistory.size() << std::endl;
    }

    friend class ComplianceAuditor;
    friend void vEmergencyFreeze(SecureAccount& account, const std::string& sReason);
};

void vEmergencyFreeze(SecureAccount& account, const std::string& sReason) {
    account.p_bIsActive = false;
    account.vLogTransaction("EMERGENCY FREEZE: " + sReason);
    std::cout << "EMERGENCY: Account " << account.p_sAccountNumber
              << " frozen (" << sReason << ")" << std::endl;
}

class ComplianceAuditor {
public:
    static void vPerformAudit(const SecureAccount& account) {
        std::cout << "\n=== COMPLIANCE AUDIT ===\n"
                  << "Account:      " << account.p_sAccountNumber << "\n"
                  << "Balance:      $" << std::fixed << std::setprecision(2) << account.p_dBalance << "\n"
                  << "Total Logs:   " << account.p_vecTransactionHistory.size() << "\n"
                  << "Recent Transactions:\n";

        std::size_t totalCount = account.p_vecTransactionHistory.size();
        std::size_t displayCount = std::min<std::size_t>(5, totalCount);
        for (std::size_t i = totalCount - displayCount; i < totalCount; ++i) {
            std::cout << "  - " << account.p_vecTransactionHistory[i] << "\n";
        }
        std::cout << "Audit completed." << std::endl;
    }
};

int main() {
    std::cout << "=== Financial Account Security Demo ===" << std::endl;

    std::cout << "\n1. Insecure account (direct public manipulation):\n";
    InsecureAccount insecure;
    insecure.sAccountNumber = "ACC001";
    insecure.sOwnerName = "John Doe";
    insecure.dBalance = 1000.0;
    insecure.dBalance = -5000.0; // Unchecked invalid state
    insecure.vDisplayAccount();

    std::cout << "\n2. Secure account (encapsulated & validated):\n";
    try {
        SecureAccount secure("ACC002", "Jane Smith", "Checking", 1500.0);
        secure.vDisplayAccount();

        std::cout << "\nTesting deposits:\n";
        secure.bDeposit(500.0);
        secure.bDeposit(-100.0);
        secure.bDeposit(60000.0);

        std::cout << "\nTesting withdrawals:\n";
        secure.bWithdraw(200.0);
        secure.bWithdraw(800.0);
        secure.bWithdraw(50000.0);

        std::cout << "\n3. Emergency freeze:\n";
        vEmergencyFreeze(secure, "Suspicious activity detected");
        secure.bDeposit(100.0);

        ComplianceAuditor::vPerformAudit(secure);
    } catch (const std::exception& e) {
        std::cout << "Error creating account: " << e.what() << std::endl;
    }

    return 0;
}
