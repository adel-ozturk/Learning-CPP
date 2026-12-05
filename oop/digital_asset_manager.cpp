#include <chrono>
#include <format>
#include <iostream>
#include <string>

class DigitalAsset {
private:
    std::string p_sFileName;
    std::string p_sFileType;
    double p_dFileSizeMB;
    std::string p_sCreationDate;
    bool p_bIsActive;
    static int s_iTotalAssets;

    static std::string sGetTimestamp() {
        auto now = std::chrono::system_clock::now();
        // C++20 <format> timestamp (seconds precision)
        return std::format("{:%Y-%m-%d %H:%M:%S}", std::chrono::floor<std::chrono::seconds>(now));
    }

public:
    DigitalAsset()
        : p_sFileName("untitled"),
          p_sFileType("unknown"),
          p_dFileSizeMB(0.0),
          p_sCreationDate(sGetTimestamp()),
          p_bIsActive(true) {
        ++s_iTotalAssets;
        std::cout << "[+] Default asset created: " << p_sFileName
                  << " | Total assets: " << s_iTotalAssets << std::endl;
    }

    DigitalAsset(const std::string& sName, const std::string& sType, double dSizeMB)
        : p_sFileName(sName),
          p_sFileType(sType),
          p_dFileSizeMB(dSizeMB),
          p_sCreationDate(sGetTimestamp()),
          p_bIsActive(true) {
        ++s_iTotalAssets;
        std::cout << "[+] Asset created: " << p_sFileName << " (" << p_sFileType
                  << ") | Total assets: " << s_iTotalAssets << std::endl;
    }

    DigitalAsset(const DigitalAsset& other)
        : p_sFileName(other.p_sFileName + "_copy"),
          p_sFileType(other.p_sFileType),
          p_dFileSizeMB(other.p_dFileSizeMB),
          p_sCreationDate(other.p_sCreationDate),
          p_bIsActive(other.p_bIsActive) {
        ++s_iTotalAssets;
        std::cout << "[+] Asset copied: " << p_sFileName << " from " << other.p_sFileName
                  << " | Total assets: " << s_iTotalAssets << std::endl;
    }

    ~DigitalAsset() {
        --s_iTotalAssets;
        std::cout << "[-] Asset destroyed: " << p_sFileName
                  << " | Remaining assets: " << s_iTotalAssets << std::endl;
    }

    void vDisplayInfo() const {
        std::cout << "Asset: " << p_sFileName << " [" << p_sFileType << "] - "
                  << p_dFileSizeMB << " MB - Created: " << p_sCreationDate
                  << " - Status: " << (p_bIsActive ? "Active" : "Archived") << std::endl;
    }

    void vArchive() {
        p_bIsActive = false;
        std::cout << "Asset " << p_sFileName << " archived." << std::endl;
    }

    static int iGetTotalAssets() {
        return s_iTotalAssets;
    }
};

int DigitalAsset::s_iTotalAssets = 0;

int main() {
    std::cout << "=== Digital Asset Management System ===" << std::endl;
    std::cout << "Initial total assets: " << DigitalAsset::iGetTotalAssets() << "\n\n";

    std::cout << "1. Default constructor:\n";
    DigitalAsset defaultAsset;
    defaultAsset.vDisplayInfo();

    std::cout << "\n2. Parameterized constructor:\n";
    DigitalAsset logo("company_logo.png", "image", 2.5);
    DigitalAsset video("promo_video.mp4", "video", 150.0);
    logo.vDisplayInfo();
    video.vDisplayInfo();

    std::cout << "\n3. Copy constructor and scope lifecycle:\n";
    {
        DigitalAsset logoCopy = logo;
        logoCopy.vDisplayInfo();
        logoCopy.vArchive();
        std::cout << "--- logoCopy leaving scope ---\n";
    }

    std::cout << "\n4. Remaining assets before exit: " << DigitalAsset::iGetTotalAssets() << std::endl;
    return 0;
}
