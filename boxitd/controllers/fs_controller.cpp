#include "fs_controller.h"
#include <global.h>
#include <services/fs_service.h>
#include <utils/grpc_streambuf.h>
#include <fstream>
#include <boost/log/trivial.hpp>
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

grpc::Status fs_controller::WritePackage(grpc::ServerContext *context, ::grpc::ServerReader<WriteRequest> *reader, WriteReply *response)
{

    WriteRequest rq;

    reader->Read(&rq);

    if(rq.content_case()!=WriteRequest::ContentCase::kMetadata){
        return grpc::Status(grpc::StatusCode::INVALID_ARGUMENT, "Metadata should go first");
    }


    fs_service::write(rq.metadata().branch(), rq.metadata().repo(), rq.metadata().package_name(), rq.metadata().offset(),reader);

    return grpc::Status::OK;

}

grpc::Status fs_controller::RemovePackage(grpc::ServerContext *context, const RemoveRequest *request, RemoveReply *response)
{
    return fs_service::remove(request->branch(), request->repo(), request->package_name())
           ?grpc::Status::OK
           :grpc::Status(grpc::StatusCode::NOT_FOUND, "File cannot be removed");
}

