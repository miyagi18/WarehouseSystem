#include "utils.h"
#include <iostream>

namespace Utils {
    std::string ReadLine() {
        std::string line;
        std::getline(std::cin, line);
        return line;
    }

    bool TryParseInt(const std::string& str, int& outVal) {
        try { outVal = std::stoi(str); return true; }
        catch (...) { return false; }
    }

    bool TryParseDouble(const std::string& str, double& outVal) {
        try { outVal = std::stod(str); return true; }
        catch (...) { return false; }
    }

    void ClearConsole() {
#ifdef _WIN32
        std::system("cls");
#else
        std::system("clear");
#endif
    }

    void WaitForKey() {
        std::cout << "\nНажмите Enter для продолжения...";
        ReadLine();
    }
}