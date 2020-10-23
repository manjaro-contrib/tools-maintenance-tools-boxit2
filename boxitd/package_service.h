#pragma once
#include <map>
#include <string>
#include <vector>
#include "package.h"
class package_service
{
public:
    static std::map<std::string, const std::vector<package>> pull(const std::string& branch);
    static bool sync(const std::string& = "all");
};
