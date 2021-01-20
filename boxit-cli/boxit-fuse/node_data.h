#pragma once
#include <sys/stat.h>
#include <any>
#include <string>
#include <vector>
#include <types.h>
#include "fs_accessor.h"
#include <package.h>
#include <global.h>
#include <grpc++/grpc++.h>
#include <sys/types.h>
#include <unistd.h>
inline auto host = global::settings.get<std::string>("host").value_or("localhost");
inline auto port = global::settings.get<std::string>("port").value_or(std::to_string(global::defaultPort));
inline static std::shared_ptr<grpc::Channel> channel = grpc::CreateChannel(host+":"+port,
                                                                    grpc::InsecureChannelCredentials());


class node_data {
public:
    virtual ~node_data() = default;
    virtual struct stat getattr() = 0;
    virtual std::any read() = 0;
    virtual std::set<std::string> readdir() = 0;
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
    virtual std::set<std::string> readdir() override
    {
        return fs_accessor(channel).get_root();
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
    virtual std::set<std::string> readdir() override
    {
        return fs_accessor(channel).get_branch(m_name);
    }

private:
    branch_t m_name;
};

class node_data_repo : public node_data {
public:
    explicit node_data_repo(const branch_t& branch_name, const repo_t& repo_name):m_branch(branch_name),m_repo(repo_name){}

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
    virtual std::set<std::string> readdir() override
    {
        return fs_accessor(channel).get_repo_packages(m_branch,m_repo);

    }
private:
    branch_t m_branch;
    repo_t m_repo;
};

class node_data_package : public node_data {
    virtual struct stat getattr() override
    {
        struct stat result;
        result.st_uid = getuid();
        result.st_gid = getgid();

        result.st_mode = S_IFREG;

        return result;
    }
    virtual std::any read() override
    {
    }
    virtual std::set<std::string> readdir() override
    {
        return {};
    }

private:
    package m_pkg;
};
