#include "fs_controller.h"
#include <global.h>
#include <services/fs_service.h>
fs_controller::fs_controller()
{

}

FsReply fs_controller::fs(const FsRequest &rq)
{
    FsReply repl;
    ///TODO permissions support
    switch(rq.op()){
    case GetBranches:

        for(const auto& branch : fs_service::get_branches()){
            repl.add_branches(branch);
        }

        break;
    case GetRepos:


        for(const auto& repo : fs_service::get_repos(rq.branch())){
            std::cout<<repo<<"\n";
            repl.add_repos(repo);
        }

        break;
    case Read:



        break;
    case Write:



        break;
    }
    return repl;

}
