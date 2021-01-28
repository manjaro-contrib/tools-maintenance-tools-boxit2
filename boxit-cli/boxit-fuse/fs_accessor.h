#pragma once
#include <protos/filesystem.grpc.pb.h>
#include <types.h>
#include <package.h>
#include <services/service_base.h>

class fs_accessor : public service_base<FileSystem>
{
public:
    fs_accessor(std::shared_ptr<grpc::ChannelInterface> channelIf)
        : service_base<FileSystem>(channelIf)
    {}

    std::set<branch_t> get_root();
    std::set<repo_t> get_branch(const branch_t& branch);
    std::set<std::string> get_repo_packages(const branch_t& branch, const repo_t& repo);
};
