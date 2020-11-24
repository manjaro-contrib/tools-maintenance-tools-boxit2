#pragma once
#include <filesystem>
#include <string>
#include <types.h>
class repository_paths
{
public:
    repository_paths(const std::filesystem::path& root);

    std::filesystem::path pool();

    std::filesystem::path terminal(const branch_t& branch, const repo_t& repository);

    std::filesystem::path pool_package(const std::string& package_name);

    std::filesystem::path package(const branch_t& branch, const repo_t& repository, const std::string& package_name);

    std::filesystem::path database(const branch_t& branch, const repo_t& repository);

private:
    std::filesystem::path m_root_path;
};
