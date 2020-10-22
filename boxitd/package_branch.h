#pragma once
#include "package.h"
#include "package_repository.h"
#include <map>
#include <string>
class package_tree
{
public:
    package_tree();
    package_tree(const std::string& branch, std::map<std::string, std::vector<std::shared_ptr<package_source>>>);

    void sync();

    std::vector<package> get_packages(const std::string& repo_name) const;
    std::map<std::string,const std::vector<package>> get_packages() const;

private:
    std::map<std::string, package_repository> m_tree;
};
