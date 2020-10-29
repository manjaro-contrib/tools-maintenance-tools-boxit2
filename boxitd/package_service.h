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
    static bool sync(const std::string& = "all");
    static bool snap(const branch_t& from, const branch_t& to);

    static std::set<branch_t> branches();
};
