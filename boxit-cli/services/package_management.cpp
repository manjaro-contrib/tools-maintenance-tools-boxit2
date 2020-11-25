#include "package_management.h"
#include <protos/package.pb.h>
#include <routes.h>
package_management::package_management()
{

}

bool package_management::sync(const std::string &repo)
{
    SyncRequest rq;

    rq.set_repo(repo);

    SyncReply rep = service_base::send_data<SyncRequest, SyncReply>(MessageType::Sync, rq);

    return rep.ok();

}

bool package_management::snap(const std::string &source_branch, const std::string &target_branch)
{
    SnapshotRequest rq;

    rq.set_source_branch(source_branch);
    rq.set_target_branch(target_branch);

    SnapshotReply repl = service_base::send_data<SnapshotRequest, SnapshotReply>(MessageType::Snap, rq);

    return repl.ok();
}

std::map<std::string, std::vector<std::string> > package_management::pull(const std::string &branch)
{
    PullRequest rq;

    rq.set_branch(branch);

    PullReply rep = service_base::send_data<PullRequest, PullReply>(MessageType::Pull, rq);
    std::map<std::string,  std::vector<std::string> > result;

    for(auto& [repo, pkgs] : rep.package_tree()){
        result[repo] = {};
        for(auto& pkg: pkgs.package_list()){
            result[repo].emplace_back(pkg.name());
        }
    }
    return result;
}

std::set<std::string> package_management::pull_branches()
{
    std::set<std::string> result;
    PullBranchesReply repl =  service_base::send_data<PullBranchesRequest, PullBranchesReply>(MessageType::PullBranches, {});

    for(auto& br : repl.branches()){
        result.emplace(br);
    }
    return result;
}
