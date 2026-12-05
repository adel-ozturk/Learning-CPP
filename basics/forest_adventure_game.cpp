#include <cctype>
#include <iostream>
#include <string>

int main() {
    std::string sPlayerChoice;
    std::cout << "Welcome to the Forest Adventure!" << std::endl;
    std::cout << "You stand at a crossroads in a mysterious forest." << std::endl;
    std::cout << "Do you want to go 'left', 'right' or 'forward'? ";

    std::cin >> sPlayerChoice;
    for (char& c : sPlayerChoice) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }

    if (sPlayerChoice == "left") {
        std::cout << "You discover a hidden treasure chest!" << std::endl;
        std::cout << "Inside you find 100 gold coins." << std::endl;
    } else if (sPlayerChoice == "right") {
        std::cout << "You meet a wise old sage." << std::endl;
        std::cout << "The sage gives you a magical potion." << std::endl;
    } else if (sPlayerChoice == "forward") {
        std::cout << "You reach a steep cliff overlooking the valley." << std::endl;
        std::cout << "Carefully, you spot a narrow trail leading down." << std::endl;
    } else {
        std::cout << "You stand still, unsure of your choice." << std::endl;
        std::cout << "Time passes and nothing happens." << std::endl;
    }

    return 0;
}
