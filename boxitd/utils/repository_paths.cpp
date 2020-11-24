#include "repository_paths.h"
#include <global.h>
repository_paths::repository_paths(const std::filesystem::path &root)
    :m_root_path(root)
{

}

std::filesystem::path repository_paths::pool()
{
    return m_root_path / global::pool_path;
}

std::filesystem::path repository_paths::terminal(const branch_t &branch, const repo_t &repository)
{
    return m_root_path / branch / repository;
}

std::filesystem::path repository_paths::pool_package(const std::string &package_name)
{
    return pool() / package_name;
}

std::filesystem::path repository_paths::package(const branch_t &branch, const repo_t &repository, const std::string &package_name)
{
    return terminal(branch, repository) / package_name;
}

std::filesystem::path repository_paths::database(const branch_t &branch, const repo_t &repository)
{
    return terminal(branch,repository) / (repository + ".db");
}
