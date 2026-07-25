#include <iostream>

#include "titan/core/version.hpp"

int main()
{
    std::cout << "=====================================\n";
    std::cout << "         TitanDB X Engine\n";
    std::cout << "=====================================\n\n";

    std::cout << "Version : "
              << titan::core::Version::string()
              << '\n';

    std::cout << "Status  : Development\n";
    std::cout << "Engine  : Initialized Successfully\n\n";

    std::cout << "Welcome to TitanDB X!\n";

    return 0;
}