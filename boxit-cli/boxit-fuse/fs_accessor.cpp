#include "fs_accessor.h"
#include <protos/filesystem.pb.h>
fs_accessor::fs_accessor()
{

}

std::vector<branch_t> fs_accessor::get_branches()
{
    FsRequest rq;
    rq.set_op(Operation::GetBranches);

    FsReply repl = send_data<FsRequest,FsReply>(MessageType::Fs, rq);

    return {repl.mutable_branches()->begin(), repl.mutable_branches()->end()};
}

std::vector<repo_t> fs_accessor::get_repos(const branch_t &branch)
{

    FsRequest rq;
    rq.set_op(Operation::GetRepos);
    rq.set_branch(branch);

    FsReply repl = send_data<FsRequest,FsReply>(MessageType::Fs, rq);

    return {repl.mutable_repos()->begin(), repl.mutable_repos()->end()};
}
