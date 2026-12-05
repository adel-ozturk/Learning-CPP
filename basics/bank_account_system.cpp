#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

constexpr std::size_t MAX_ACCOUNTS = 100;
constexpr double MAX_BALANCE = 1000000.0;

constexpr double USD_TO_EUR = 0.85;
constexpr double USD_TO_JPY = 110.0;
constexpr double EUR_TO_USD = 1.18;
constexpr double JPY_TO_USD = 0.0091;

struct Account {
    int iAccountNumber;
    std::string sOwnerName;
    double dBalance;
    char cAccountType; // 'S' for Savings, 'C' for Checking
};

void vClearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void vDisplayMenu() {
    std::cout << "\n===== MENU =====\n"
              << "1. Create a new account\n"
              << "2. Deposit money\n"
              << "3. Withdraw money\n"
              << "4. Calculate interest\n"
              << "5. Convert currency\n"
              << "6. Display all accounts\n"
              << "7. Test boundary conditions\n"
              << "8. Exit\n";
}

void vDisplayAccountSummary(const Account& acc) {
    std::cout << "\nAccount Number: " << acc.iAccountNumber << "\n"
              << "Owner: " << acc.sOwnerName << "\n"
              << "Type: " << (acc.cAccountType == 'S' ? "Savings" : "Checking") << "\n"
              << "Balance: $" << std::fixed << std::setprecision(2) << acc.dBalance << std::endl;
}

Account createAccount(int iAccountNum) {
    Account newAcc;
    newAcc.iAccountNumber = iAccountNum;

    std::cout << "Enter account owner name: ";
    vClearInput();
    std::getline(std::cin, newAcc.sOwnerName);

    double dInitialBalance = 0.0;
    std::cout << "Enter initial balance: $";
    while (!(std::cin >> dInitialBalance) || dInitialBalance < 0.0 || dInitialBalance > MAX_BALANCE) {
        std::cout << "Invalid balance (0 - " << MAX_BALANCE << "). Try again: $";
        vClearInput();
    }
    newAcc.dBalance = dInitialBalance;

    char cType = 'C';
    std::cout << "Enter account type (S for Savings, C for Checking): ";
    std::cin >> cType;
    cType = static_cast<char>(std::toupper(static_cast<unsigned char>(cType)));
    newAcc.cAccountType = (cType == 'S') ? 'S' : 'C';

    return newAcc;
}

bool bDeposit(Account& acc, double dAmount) {
    if (dAmount <= 0.0) {
        std::cout << "Error: Deposit amount must be positive." << std::endl;
        return false;
    }
    if (acc.dBalance + dAmount > MAX_BALANCE) {
        std::cout << "Error: Deposit exceeds maximum allowed balance ($"
                  << std::fixed << std::setprecision(2) << MAX_BALANCE << ")." << std::endl;
        return false;
    }
    acc.dBalance += dAmount;
    return true;
}

bool bWithdraw(Account& acc, double dAmount) {
    if (dAmount > 0.0 && dAmount <= acc.dBalance) {
        acc.dBalance -= dAmount;
        return true;
    }
    return false;
}

double dCalculateInterest(const Account& acc, int iDays) {
    if (iDays <= 0) {
        return 0.0;
    }
    double dAnnualRate = (acc.cAccountType == 'S') ? 0.03 : 0.01;
    double dDailyRate = dAnnualRate / 365.0;
    double dRawInterest = acc.dBalance * dDailyRate * static_cast<double>(iDays);
    return std::round(dRawInterest * 100.0) / 100.0;
}

double dConvertCurrency(double dAmount, char cFromCurrency, char cToCurrency) {
    cFromCurrency = static_cast<char>(std::toupper(static_cast<unsigned char>(cFromCurrency)));
    cToCurrency = static_cast<char>(std::toupper(static_cast<unsigned char>(cToCurrency)));

    if (cFromCurrency == cToCurrency) {
        return dAmount;
    }

    double dInUsd = dAmount;
    if (cFromCurrency == 'E') {
        dInUsd = dAmount * EUR_TO_USD;
    } else if (cFromCurrency == 'J') {
        dInUsd = dAmount * JPY_TO_USD;
    }

    if (cToCurrency == 'E') {
        return dInUsd * USD_TO_EUR;
    }
    if (cToCurrency == 'J') {
        return dInUsd * USD_TO_JPY;
    }
    return dInUsd;
}

Account* pFindAccount(std::vector<Account>& vecAccounts, int iAccNum) {
    for (Account& acc : vecAccounts) {
        if (acc.iAccountNumber == iAccNum) {
            return &acc;
        }
    }
    return nullptr;
}

void vTestBoundaryConditions() {
    std::cout << "\n===== TESTING BOUNDARY CONDITIONS =====" << std::endl;

    Account testAcc{999, "Test Account", 1000.0, 'S'};
    vDisplayAccountSummary(testAcc);

    // 1. Large deposit exceeding MAX_BALANCE is rejected safely
    double dLargeAmount = 2000000000.0;
    std::cout << "\nTest 1: Large deposit of $" << std::fixed << std::setprecision(2) << dLargeAmount << std::endl;
    bDeposit(testAcc, dLargeAmount);
    vDisplayAccountSummary(testAcc);

    // 2. Full double precision for interest calculation
    testAcc.dBalance = 100.0;
    double dRate = 0.03333333;
    double dDailyRate = dRate / 365.0;
    double dInterest = testAcc.dBalance * dDailyRate * 30.0;

    std::cout << "\nTest 2: Decimal precision" << std::endl;
    std::cout << "Interest rate: " << std::setprecision(6) << dRate * 100.0 << "%" << std::endl;
    std::cout << "Daily rate: " << dDailyRate << std::endl;
    std::cout << "Interest for 30 days: $" << std::setprecision(4) << dInterest << std::endl;

    // 3. Double precision currency conversion
    double dLargeBalance = 1000000.0;
    double dEurAmount = dConvertCurrency(dLargeBalance, 'U', 'E');
    double dJpyAmount = dConvertCurrency(dLargeBalance, 'U', 'J');

    std::cout << "\nTest 3: Currency conversion precision" << std::endl;
    std::cout << std::setprecision(2);
    std::cout << "Original amount: $" << dLargeBalance << std::endl;
    std::cout << "Converted to EUR: " << dEurAmount << " EUR" << std::endl;
    std::cout << "Converted to JPY: " << dJpyAmount << " JPY" << std::endl;

    // 4. Safe integer overflow check using 64-bit arithmetic
    int iMaxInt = std::numeric_limits<int>::max();
    int iSmallInt = 100;
    std::cout << "\nTest 4: Overflow prevention" << std::endl;
    std::cout << "Max int: " << iMaxInt << ", adding: " << iSmallInt << std::endl;
    if (iSmallInt > std::numeric_limits<int>::max() - iMaxInt) {
        long long llSafeSum = static_cast<long long>(iMaxInt) + static_cast<long long>(iSmallInt);
        std::cout << "Detected int overflow! Safe 64-bit result: " << llSafeSum << std::endl;
    }
}

int main() {
    std::cout << "===== BANK ACCOUNT SYSTEM =====" << std::endl;

    std::vector<Account> vecAccounts;
    int iChoice = 0;
    int iAccountCounter = 100;

    do {
        vDisplayMenu();
        std::cout << "Enter your choice: ";
        if (!(std::cin >> iChoice)) {
            std::cout << "Invalid input. Please enter a number." << std::endl;
            vClearInput();
            continue;
        }

        switch (iChoice) {
            case 1: {
                if (vecAccounts.size() < MAX_ACCOUNTS) {
                    Account newAcc = createAccount(iAccountCounter++);
                    vecAccounts.push_back(newAcc);
                    std::cout << "Account created successfully!" << std::endl;
                    vDisplayAccountSummary(newAcc);
                } else {
                    std::cout << "Maximum number of accounts reached." << std::endl;
                }
                break;
            }
            case 2: {
                int iAccNum = 0;
                double dAmount = 0.0;
                std::cout << "Enter account number: ";
                std::cin >> iAccNum;
                Account* pAcc = pFindAccount(vecAccounts, iAccNum);
                if (pAcc != nullptr) {
                    std::cout << "Enter amount to deposit: $";
                    std::cin >> dAmount;
                    if (bDeposit(*pAcc, dAmount)) {
                        std::cout << "Deposit successful!" << std::endl;
                        vDisplayAccountSummary(*pAcc);
                    }
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            }
            case 3: {
                int iAccNum = 0;
                double dAmount = 0.0;
                std::cout << "Enter account number: ";
                std::cin >> iAccNum;
                Account* pAcc = pFindAccount(vecAccounts, iAccNum);
                if (pAcc != nullptr) {
                    std::cout << "Enter amount to withdraw: $";
                    std::cin >> dAmount;
                    if (bWithdraw(*pAcc, dAmount)) {
                        std::cout << "Withdrawal successful!" << std::endl;
                        vDisplayAccountSummary(*pAcc);
                    } else {
                        std::cout << "Insufficient funds or invalid amount." << std::endl;
                    }
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            }
            case 4: {
                int iAccNum = 0;
                int iDays = 0;
                std::cout << "Enter account number: ";
                std::cin >> iAccNum;
                Account* pAcc = pFindAccount(vecAccounts, iAccNum);
                if (pAcc != nullptr) {
                    std::cout << "Enter number of days: ";
                    std::cin >> iDays;
                    double dInterest = dCalculateInterest(*pAcc, iDays);
                    std::cout << std::fixed << std::setprecision(2);
                    std::cout << "Interest earned after " << iDays << " days: $" << dInterest << std::endl;
                    std::cout << "Balance with interest: $" << (pAcc->dBalance + dInterest) << std::endl;
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            }
            case 5: {
                int iAccNum = 0;
                char cFrom = 'U';
                char cTo = 'E';
                std::cout << "Enter account number: ";
                std::cin >> iAccNum;
                Account* pAcc = pFindAccount(vecAccounts, iAccNum);
                if (pAcc != nullptr) {
                    std::cout << "Available currencies: U (USD), E (EUR), J (JPY)\n";
                    std::cout << "From currency (U/E/J): ";
                    std::cin >> cFrom;
                    std::cout << "To currency (U/E/J): ";
                    std::cin >> cTo;

                    double dConverted = dConvertCurrency(pAcc->dBalance, cFrom, cTo);
                    char cTarget = static_cast<char>(std::toupper(static_cast<unsigned char>(cTo)));
                    std::string sUnit = (cTarget == 'E') ? " EUR" : (cTarget == 'J' ? " JPY" : " USD");
                    std::cout << "Converted amount: " << std::fixed << std::setprecision(2)
                              << dConverted << sUnit << std::endl;
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            }
            case 6: {
                if (vecAccounts.empty()) {
                    std::cout << "No accounts to display." << std::endl;
                } else {
                    std::cout << "\n===== ACCOUNT SUMMARIES =====" << std::endl;
                    for (const Account& acc : vecAccounts) {
                        vDisplayAccountSummary(acc);
                        std::cout << "----------------------------" << std::endl;
                    }
                }
                break;
            }
            case 7:
                vTestBoundaryConditions();
                break;
            case 8:
                std::cout << "Exiting program." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
    } while (iChoice != 8);

    return 0;
}
