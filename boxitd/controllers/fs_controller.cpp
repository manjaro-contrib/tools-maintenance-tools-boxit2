#include "fs_controller.h"
#include <global.h>
#include <services/fs_service.h>

grpc::Status fs_controller::GetRoot(grpc::ServerContext* context,[[maybe_unused]] const RootRequest* request, RootReply* response)
{
    auto branches = fs_service::get_branches();
    *response->mutable_branches() = {branches.begin(), branches.end()};

    return grpc::Status::OK;
}

grpc::Status fs_controller::GetBranch(grpc::ServerContext *context, const BranchRequest *request, BranchReply *response)
{
    auto repos = fs_service::get_repos(request->name());

    *response->mutable_repos() = {repos.begin(), repos.end()};

    return grpc::Status::OK;
}

grpc::Status fs_controller::GetRepoPackages(grpc::ServerContext *context, const PackagesRequest *request, PackagesReply *response)
{
    auto pkgs = fs_service::get_packages(request->branch(), request->repo());

    for(const auto& pkg : pkgs){
        response->add_packages(pkg.filename());
    }


    return grpc::Status::OK;
}

grpc::Status fs_controller::GetPackage(grpc::ServerContext *context, const PackageRequest *request, PackageReply *response)
{

}
