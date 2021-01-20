#pragma once
#include <protos/package.pb.h>
#include <protos/package.grpc.pb.h>
#include <controllers/base_controller.h>
class package_controller: public PackageController::Service
{
// public:
//     PullReply pull(const PullRequest&);
//     SyncReply sync(const SyncRequest&);
//     PullBranchesReply pull_branches(const PullBranchesRequest&);
//     SnapshotReply snap(const SnapshotRequest&);
    ::grpc::Status Snap(::grpc::ServerContext * context, const ::SnapshotRequest * request, ::SnapshotReply * response) override;
    ::grpc::Status Sync(::grpc::ServerContext * context, const ::SyncRequest * request, ::SyncReply * response) override;

};
