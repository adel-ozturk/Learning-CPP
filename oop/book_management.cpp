#include <iostream>
#include <string>

class Book {
private:
    std::string p_sTitle;
    std::string p_sAuthor;
    int p_iPages;
    bool p_bIsAvailable;

public:
    Book(const std::string& sTitle, const std::string& sAuthor, int iPageCount)
        : p_sTitle(sTitle), p_sAuthor(sAuthor), p_iPages(iPageCount), p_bIsAvailable(true) {}

    std::string sGetTitle() const { return p_sTitle; }
    std::string sGetAuthor() const { return p_sAuthor; }
    int iGetPages() const { return p_iPages; }
    bool bIsAvailable() const { return p_bIsAvailable; }

    void vSetPages(int iNewPages) {
        if (iNewPages > 0) {
            p_iPages = iNewPages;
        }
    }

    void vSetAvailability(bool bStatus) {
        p_bIsAvailable = bStatus;
    }

    void vDisplayInfo() const {
        std::cout << "Title:     " << p_sTitle << "\n"
                  << "Author:    " << p_sAuthor << "\n"
                  << "Pages:     " << p_iPages << "\n"
                  << "Available: " << (p_bIsAvailable ? "Yes" : "No") << "\n"
                  << "------------------------" << std::endl;
    }
};

int main() {
    Book book1("The C++ Programming Language", "Bjarne Stroustrup", 1376);
    Book book2("Clean Code", "Robert C. Martin", 464);
    Book book3("Effective Modern C++", "Scott Meyers", 334);

    book1.vDisplayInfo();
    book2.vDisplayInfo();
    book3.vDisplayInfo();

    std::cout << "Checking out: " << book1.sGetTitle() << std::endl;
    book1.vSetAvailability(false);
    book1.vDisplayInfo();

    return 0;
}
