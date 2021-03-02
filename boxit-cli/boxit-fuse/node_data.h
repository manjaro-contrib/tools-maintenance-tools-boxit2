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



class node_data {
public:
    virtual ~node_data() = default;
    virtual struct stat getattr() = 0;
    virtual std::any read(){return {};}
    virtual std::set<std::string> readdir(){return {};};
    virtual void write(std::istream& data, off_t offset){}
    virtual bool unlink(){return false;}

    void set_channel(std::shared_ptr<grpc::Channel> channel){
        m_channel = channel;
    }

protected:
    std::shared_ptr<grpc::Channel> m_channel;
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
    virtual std::set<std::string> readdir() override
    {
        return fs_accessor(m_channel).get_root();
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

    virtual std::set<std::string> readdir() override
    {
        return fs_accessor(m_channel).get_branch(m_name);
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

    virtual std::set<std::string> readdir() override
    {
        return fs_accessor(m_channel).get_repo_packages(m_branch,m_repo);

    }
private:
    branch_t m_branch;
    repo_t m_repo;
};


///TODO: For now handles signatures as well
class node_data_package : public node_data {
public:
    explicit node_data_package(const branch_t& branch_name, const repo_t& repo_name, const package& pkg):m_branch(branch_name),m_repo(repo_name), m_pkg(pkg){}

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
        ///TODO
    }

    virtual void write(std::istream& data, off_t offset) override
    {
        fs_accessor(m_channel).write(m_branch, m_repo, m_pkg, offset, data);
    }

    virtual bool unlink() override
    {
        return fs_accessor(m_channel).remove(m_branch, m_repo, m_pkg);
    }

private:
    branch_t m_branch;
    repo_t m_repo;
    package m_pkg;
};
