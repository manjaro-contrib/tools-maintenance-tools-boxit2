#pragma once
#include <protos/filesystem.grpc.pb.h>
#include <types.h>
#include <package.h>

class fs_accessor
{
public:
    fs_accessor(std::shared_ptr<grpc::ChannelInterface> channelIf)
        :m_stub(FileSystem::NewStub(channelIf)){}

    std::set<branch_t> get_root();
    std::set<repo_t> get_branch(const branch_t& branch);
    std::set<std::string> get_repo_packages(const branch_t& branch, const repo_t& repo);
private:
    std::unique_ptr<FileSystem::Stub> m_stub;
};
