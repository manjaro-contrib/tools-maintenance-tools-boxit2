#pragma once
#include <sys/stat.h>
#include <any>
#include <string>
#include <vector>
#include <types.h>
#include "fs_accessor.h"
#include <package.h>
class node_data {
public:
    virtual struct stat getattr() = 0;
    virtual std::any read() = 0;
    virtual std::vector<std::string> readdir() = 0;
};

class node_data_root : public node_data {
public:
    virtual struct stat getattr() override
    {
        struct stat result;
        result.st_uid = getuid();
        result.st_gid = getgid();

        result.st_mode = S_IFDIR;

        return result;
    }
    virtual std::any read() override
    {
    }
    virtual std::vector<std::string> readdir() override
    {
        return fs_accessor().get_branches();
    }
};

class node_data_branch : public node_data {
public:
    explicit node_data_branch(const branch_t& branch_name):m_name(branch_name){}

    virtual struct stat getattr() override
    {
        struct stat result;
        result.st_uid = getuid();
        result.st_gid = getgid();

        result.st_mode = S_IFDIR;

        return result;
    }
    virtual std::any read() override
    {

    }
    virtual std::vector<std::string> readdir() override
    {
        return fs_accessor().get_repos(m_name);
    }

private:
    branch_t m_name;
};

class node_data_repo : public node_data {
public:
    explicit node_data_repo(const repo_t& repo_name):m_name(repo_name){}

    virtual struct stat getattr() override
    {
        struct stat result;
        result.st_uid = getuid();
        result.st_gid = getgid();

        result.st_mode = S_IFDIR;

        return result;
    }
    virtual std::any read() override
    {
    }
    virtual std::vector<std::string> readdir() override
    {
        return {};
    }
private:
    repo_t m_name;
};

class node_data_package : public node_data {

private:
    package m_pkg;
};
