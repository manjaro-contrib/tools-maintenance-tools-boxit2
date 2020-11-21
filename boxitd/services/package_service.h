#pragma once
#include <map>
#include <string>
#include <set>
#include "package.h"
#include "double_map.h"
#include <models/packages/package_repository.h>
class package_service
{
public:
    static std::map<std::string, std::set<package>> pull(const std::string& branch);
    static bool sync(const std::string& = "all");
    static bool snap(const branch_t& from, const branch_t& to);

    static std::set<branch_t> branches();
};
