#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <algorithm>
#include <cctype>
#include <locale>

namespace Utils {
inline bool IsNullOrWhiteSpace(const std::string& str) {
    return std::all_of(str.begin(), str.end(), [](unsigned char c) { return std::isspace(c) != 0; });
}

inline std::string ToLower(std::string str) {
    // Стабильное преобразование для Windows/MSVC
    try { std::locale::global(std::locale("ru_RU.UTF-8")); } 
    catch (...) { try { std::locale::global(std::locale("Russian_Russia.1251")); } catch (...) {} }
    
    const auto& facet = std::use_facet<std::ctype<char>>(std::locale());
    facet.tolower(&str[0], &str[0] + str.size());
    return str;
}

std::string ReadLine();
bool TryParseInt(const std::string& str, int& outVal);
bool TryParseDouble(const std::string& str, double& outVal);
void ClearConsole();
void WaitForKey();
}

#endif // UTILS_H