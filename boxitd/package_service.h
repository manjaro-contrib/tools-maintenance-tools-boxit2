#pragma once
#include <map>
#include <string>
#include <vector>
#include "package.h"
#include "double_map.h"
#include "package_tree.h"
class package_service
{
public:
    static std::map<std::string, std::vector<package>> pull(const std::string& branch);
    static double_map<branch_t, repo_t, std::vector<package>> pull();
    static bool sync(const std::string& = "all");
};
