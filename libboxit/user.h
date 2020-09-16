#pragma once
#include <string>
#include <vector>
struct user
{
    std::string name;
    std::string password;

    std::vector<std::string> permissions;
};
