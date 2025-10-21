#include <iostream>
#include <string>

int main() {
    long version = __cplusplus;
    std::string version_str;

    if (version == 199711L) {
        version_str = "C++98 / C++03";
    } else if (version == 201103L) {
        version_str = "C++11";
    } else if (version == 201402L) {
        version_str = "C++14";
    } else if (version == 201703L) {
        version_str = "C++17";
    } else if (version == 202002L) {
        version_str = "C++20";
    } else if (version > 202002L) {
        version_str = "C++23 (atau lebih baru)";
    } else {
        version_str = "Versi tidak dikenal atau C++ lama";
    }

    std::cout << "Nilai __cplusplus: " << version << std::endl;
    std::cout << "Standar C++ yang digunakan: " << version_str << std::endl;

    return 0;
}