#include "global.h"
#include <iostream>
std::string Global::read_line(const std::string &message)
{
    std::cout<<message;
    std::string result;

    std::getline(std::cin, result);

    return result;
}
