#pragma once
#include <protos/package.pb.h>
#include <controllers/base_controller.h>
class package_controller: public base_controller
{
public:
    PullReply pull(const PullRequest&);
    SyncReply sync(const SyncRequest&);
    PullBranchesReply pull_branches(const PullBranchesRequest&);
    SnapshotReply snap(const SnapshotRequest&);
};
