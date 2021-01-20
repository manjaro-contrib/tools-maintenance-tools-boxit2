#include "fs_service.h"
#include <global.h>
fs_service::fs_service()
{

}

std::set<branch_t> fs_service::get_branches()
{
    return global::repository.branches();
}

std::set<repo_t> fs_service::get_repos(const branch_t &branch) ///TODO: check permissions
{
    return global::repository.repos();
}

std::set<package> fs_service::get_packages(const branch_t &branch, const repo_t &repo)
{
    return global::repository.get_pkgs(branch,repo);
}

bool fs_service::write(const package &pkg, const std::istream &data)
{

}

std::ostream fs_service::read(const package &pkg)
{

}
