#include "package_controller.h"
#include <services/package_service.h>
#include <algorithm>
#include <services/permissions_service.h>
#include "global.h"
// PullReply package_controller::pull(const PullRequest &req)
// {
// 
// 
//     PullReply reply;
// 
//     if ( !req.branch().empty() ) {
//         if(!permissions_service::check(user_name(), "packages.pull."+req.branch()+".*")){
//             return reply;
//         }
//         auto map = package_service::pull(req.branch());
// 
// 
//         for (auto& [key, value]: map){
//             if(!permissions_service::check(user_name(), "packages.pull."+req.branch()+"."+key)){
//                 continue;
//             }
//             PackageRepository repo;
// 
// 
// 
//             for(auto& pkg: value){
//                 auto proto_pkg = repo.add_package_list();
//                 proto_pkg->set_name(pkg.filename());
//             }
// 
// 
//             (*reply.mutable_package_tree()).insert(google::protobuf::MapPair<std::string, PackageRepository>(key,repo));
//         }
//     } else {
// 
//     }
//     return reply;
// }
// 
// SyncReply package_controller::sync(const SyncRequest &req)
// {
//     SyncReply repl;
// 
//     if(!permissions_service::check(user_name(), "packages.sync."+req.repo())){
//         return repl;
//     }
//     bool result = package_service::sync(req.repo());
//     repl.set_ok(result);
//     return repl;
// }
// 
// SnapshotReply package_controller::snap(const SnapshotRequest &req)
// {
//     branch_t source = req.source_branch();
//     branch_t target = req.target_branch();
//     SnapshotReply repl;
// 
//     if(!permissions_service::check(user_name(), "packages.snap."+source+"."+target)){
//         repl.set_ok(false);
//         return repl;
//     }
// 
//     bool result = package_service::snap(source,target);
//     repl.set_ok(result);
// 
//     return repl;
// }
// 
// PullBranchesReply package_controller::pull_branches([[maybe_unused]] const PullBranchesRequest &rq)
// {
//     PullBranchesReply reply;
// 
//     for(auto& br : package_service::branches()){
//         if(!permissions_service::check(user_name(), "packages.pull."+br+".*")){
//             return reply;
//         }
//         reply.add_branches(br);
// 
//     }
//     return reply;
// }
::grpc::Status package_controller::Snap(::grpc::ServerContext* context, const ::SnapshotRequest* request, ::SnapshotReply* response)
{
    branch_t source = request->source_branch();
    branch_t target = request->target_branch();

//     if(!permissions_service::check(user_name(), "packages.snap."+source+"."+target)){
//         repl.set_ok(false);
//         return repl;
//     }

    bool result = package_service::snap(source, target);
    response->set_ok(result);

    return grpc::Status::OK;
}

::grpc::Status package_controller::Sync(::grpc::ServerContext* context, const ::SyncRequest* request, ::SyncReply* response)
{
//     if(!permissions_service::check(user_name(), "packages.sync."+req.repo())){
//         return repl;
//     }
    bool result = package_service::sync(request->repo());
    response->set_ok(result);
 
    
    return grpc::Status::OK;
}
