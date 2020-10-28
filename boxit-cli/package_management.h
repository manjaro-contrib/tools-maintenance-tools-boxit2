#pragma once
#include <string>
#include <map>
#include <set>
#include "service_base.h"
class package_management: public service_base
{
public:
    package_management();

    static void sync(const std::string &repo);
    static void snap(const std::string &source_branch, const std::string &target_branch);
    static std::map<std::string, std::vector<std::string>> pull(const std::string& branch);
    static std::set<std::string> pull_branches();
};
