#include <algorithm>
#include <functional>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

class UserProfile {
private:
    std::string p_sUsername;
    std::string p_sEmail;
    std::string p_sPasswordHash;
    std::string p_sFullName;
    int p_iAge;
    std::vector<std::string> p_vecFriends;
    bool p_bIsPrivateProfile;
    bool p_bIsVerified;
    std::string p_sPhoneNumber;

    bool bIsValidEmail(const std::string& sMail) const {
        static const std::regex emailPattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
        return std::regex_match(sMail, emailPattern);
    }

    bool bIsValidUsername(const std::string& sUser) const {
        return sUser.length() >= 3 && sUser.length() <= 20;
    }

    static std::string sComputeHash(const std::string& sPlaintext) {
        std::size_t hashVal = std::hash<std::string>{}(sPlaintext);
        return "hash_" + std::to_string(hashVal);
    }

public:
    UserProfile(const std::string& sUser, const std::string& sMail, const std::string& sName)
        : p_iAge(0), p_bIsPrivateProfile(true), p_bIsVerified(false) {
        if (!bSetUsername(sUser)) {
            throw std::invalid_argument("Invalid username");
        }
        if (!bSetEmail(sMail)) {
            throw std::invalid_argument("Invalid email address");
        }
        if (!bSetFullName(sName)) {
            throw std::invalid_argument("Invalid full name");
        }
    }

    std::string sGetUsername() const { return p_sUsername; }
    std::string sGetEmail() const { return p_sEmail; }
    std::string sGetDisplayName() const { return p_bIsPrivateProfile ? p_sUsername : p_sFullName; }
    bool bIsProfilePrivate() const { return p_bIsPrivateProfile; }
    bool bIsUserVerified() const { return p_bIsVerified; }
    std::size_t iGetFriendCount() const { return p_vecFriends.size(); }

    bool bSetUsername(const std::string& sNewUsername) {
        if (bIsValidUsername(sNewUsername)) {
            p_sUsername = sNewUsername;
            return true;
        }
        std::cout << "Error: Username must be 3-20 characters long." << std::endl;
        return false;
    }

    bool bSetEmail(const std::string& sNewEmail) {
        if (bIsValidEmail(sNewEmail)) {
            p_sEmail = sNewEmail;
            return true;
        }
        std::cout << "Error: Invalid email format." << std::endl;
        return false;
    }

    bool bSetFullName(const std::string& sName) {
        if (!sName.empty() && sName.length() <= 100) {
            p_sFullName = sName;
            return true;
        }
        std::cout << "Error: Full name must be 1-100 characters." << std::endl;
        return false;
    }

    bool bSetAge(int iNewAge) {
        if (iNewAge >= 13 && iNewAge <= 120) {
            p_iAge = iNewAge;
            return true;
        }
        std::cout << "Error: Age must be between 13 and 120." << std::endl;
        return false;
    }

    bool bSetPassword(const std::string& sNewPassword) {
        if (sNewPassword.length() < 8) {
            std::cout << "Error: Password must be at least 8 characters long." << std::endl;
            return false;
        }
        p_sPasswordHash = sComputeHash(sNewPassword);
        return true;
    }

    bool bSetPhoneNumber(const std::string& sPhone) {
        static const std::regex phonePattern(R"(\+?[0-9\-\s]{7,20})");
        if (std::regex_match(sPhone, phonePattern)) {
            p_sPhoneNumber = sPhone;
            return true;
        }
        std::cout << "Error: Invalid phone number format." << std::endl;
        return false;
    }

    void vSetPrivateProfile(bool bPrivate) {
        p_bIsPrivateProfile = bPrivate;
        std::cout << "Profile privacy set to: " << (p_bIsPrivateProfile ? "Private" : "Public") << std::endl;
    }

    bool bAddFriend(const std::string& sFriendUsername) {
        if (sFriendUsername.empty() || sFriendUsername == p_sUsername) {
            std::cout << "Error: Cannot add invalid or self username as friend." << std::endl;
            return false;
        }
        if (std::find(p_vecFriends.begin(), p_vecFriends.end(), sFriendUsername) != p_vecFriends.end()) {
            std::cout << sFriendUsername << " is already in friend list." << std::endl;
            return false;
        }
        p_vecFriends.push_back(sFriendUsername);
        return true;
    }

    bool bRemoveFriend(const std::string& sFriendUsername) {
        auto it = std::find(p_vecFriends.begin(), p_vecFriends.end(), sFriendUsername);
        if (it == p_vecFriends.end()) {
            return false;
        }
        p_vecFriends.erase(it);
        return true;
    }

    void vDisplayProfile() const {
        std::cout << "=== User Profile ===\n"
                  << "Display Name: " << sGetDisplayName() << "\n"
                  << "Username:     " << p_sUsername << "\n"
                  << "Email:        " << (p_bIsPrivateProfile ? "[Hidden]" : p_sEmail) << "\n"
                  << "Verified:     " << (p_bIsVerified ? "Yes" : "No") << "\n"
                  << "Friends (" << p_vecFriends.size() << "): ";
        if (p_vecFriends.empty()) {
            std::cout << "None";
        } else {
            for (std::size_t i = 0; i < p_vecFriends.size(); ++i) {
                std::cout << p_vecFriends[i] << (i + 1 < p_vecFriends.size() ? ", " : "");
            }
        }
        std::cout << std::endl;
    }

    friend class PlatformModerator;
    friend void vTechnicalSupport(UserProfile& user, const std::string& sIssue);
};

class PlatformModerator {
public:
    static void vVerifyUser(UserProfile& user) {
        user.p_bIsVerified = true;
        std::cout << "[Moderator] User '" << user.p_sUsername << "' is now verified." << std::endl;
    }

    static void vInspectProfile(const UserProfile& user) {
        std::cout << "\n[Moderator Inspection]\n"
                  << "Username:  " << user.p_sUsername << "\n"
                  << "Full Name: " << user.p_sFullName << "\n"
                  << "Email:     " << user.p_sEmail << "\n"
                  << "Age:       " << user.p_iAge << "\n"
                  << "Phone:     " << (user.p_sPhoneNumber.empty() ? "N/A" : user.p_sPhoneNumber) << "\n"
                  << "Privacy:   " << (user.p_bIsPrivateProfile ? "Private" : "Public") << std::endl;
    }
};

void vTechnicalSupport(UserProfile& user, const std::string& sIssue) {
    std::cout << "\n[Tech Support] Ticket for '" << user.p_sUsername << "': " << sIssue << std::endl;
    if (sIssue == "password_reset") {
        user.p_sPasswordHash = UserProfile::sComputeHash("TempPass123!");
        std::cout << "[Tech Support] Password hash reset for " << user.p_sEmail << std::endl;
    }
}

int main() {
    try {
        UserProfile user1("JoJo", "jojo@mail.com", "John Johnson");
        user1.bSetAge(22);
        user1.bSetPassword("MySecurePass42");
        user1.bSetPhoneNumber("+49 151 2345678");
        user1.bAddFriend("Alice99");
        user1.bAddFriend("BobDev");
        user1.bAddFriend("Alice99"); // Duplicate test

        user1.vDisplayProfile();

        std::cout << "\nSwitching profile to public...\n";
        user1.vSetPrivateProfile(false);
        user1.bRemoveFriend("BobDev");
        PlatformModerator::vVerifyUser(user1);
        user1.vDisplayProfile();

        PlatformModerator::vInspectProfile(user1);
        vTechnicalSupport(user1, "password_reset");

        std::cout << "\nTesting invalid inputs:\n";
        user1.bSetAge(10);
        user1.bSetEmail("not-an-email");
    } catch (const std::exception& e) {
        std::cout << "Profile creation failed: " << e.what() << std::endl;
    }

    return 0;
}
