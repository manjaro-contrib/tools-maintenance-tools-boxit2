#include "fs_accessor.h"
#include <protos/filesystem.pb.h>
std::set<branch_t> fs_accessor::get_root()
{
    RootRequest rq;
    RootReply rp;
    grpc::ClientContext ctx;

    auto status = m_stub->GetRoot(&ctx,rq,&rp);
    if(!status.ok()){
        return {};
    }

    return {rp.mutable_branches()->begin(),rp.mutable_branches()->end()};



//    FsRequest rq;
//    rq.set_op(Operation::GetBranches);

//    FsReply repl = send_data<FsRequest,FsReply>(MessageType::Fs, rq);

//    return {repl.mutable_branches()->begin(), repl.mutable_branches()->end()};
}

std::set<repo_t> fs_accessor::get_branch(const branch_t &branch)
{
    BranchRequest rq;
    BranchReply rp;
    grpc::ClientContext ctx;

    rq.set_name(branch);

    auto status = m_stub->GetBranch(&ctx, rq, &rp);

    if(!status.ok()){
        return {};
    }
    return {rp.mutable_repos()->begin(), rp.mutable_repos()->end()};
}

std::set<std::string> fs_accessor::get_repo_packages(const branch_t &branch, const repo_t &repo)
{
    PackagesRequest rq;
    PackagesReply rp;
    grpc::ClientContext ctx;

    rq.set_branch(branch);
    rq.set_repo(repo);

    auto status = m_stub->GetRepoPackages(&ctx,rq,&rp);

    if(!status.ok()){
        return {};
    }
    return {rp.mutable_packages()->begin(), rp.mutable_packages()->end()};
}
