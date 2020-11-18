#pragma once
#include <protos/package.pb.h>
class package_controller
{
public:
    static PullReply pull(const PullRequest&);
    static SyncReply sync(const SyncRequest&);
    static PullBranchesReply pull_branches(const PullBranchesRequest&);
    static SnapshotReply snap(const SnapshotRequest&);
};
