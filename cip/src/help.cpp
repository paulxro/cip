#include "../inc/help.hpp"

void print_help(void) {
    std::cout << "CIP -- CIP Installs Packages\n\n";
    std::cout << "[USAGE] ./cip [package_name]\n\n";
    std::cout << "Options:\n";
    std::cout << "\t --help -h\n";

    exit(1);
}