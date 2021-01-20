#include "package_management.h"
#include <protos/package.pb.h>
#include <routes.h>

bool package_management::sync(const std::string &repo)
{
    SyncRequest rq;

    rq.set_repo(repo);

    SyncReply rep;
    
    grpc::ClientContext ctx;
    
    m_stub->Sync(&ctx,rq,&rep);

    return rep.ok();

}

bool package_management::snap(const std::string &source_branch, const std::string &target_branch)
{
    SnapshotRequest rq;

    rq.set_source_branch(source_branch);
    rq.set_target_branch(target_branch);

    SnapshotReply repl;
    
    grpc::ClientContext ctx;

    m_stub->Snap(&ctx, rq, &repl);

    return repl.ok();
}
