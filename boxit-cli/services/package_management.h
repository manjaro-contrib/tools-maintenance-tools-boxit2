#pragma once
#include <string>
#include <map>
#include <set>
#include "service_base.h"
#include <protos/package.grpc.pb.h>
class package_management
{
public:
    package_management(std::shared_ptr<grpc::ChannelInterface> channelIf)
    :m_stub(PackageController::NewStub(channelIf)){}

    bool sync(const std::string &repo);
    bool snap(const std::string &source_branch, const std::string &target_branch);
    
private:
    std::unique_ptr<PackageController::Stub> m_stub;
};
