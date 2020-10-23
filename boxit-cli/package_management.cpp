#include "package_management.h"
#include <protos/package.pb.h>
#include <routes.h>
package_management::package_management()
{

}

void package_management::sync(const std::string &repo)
{
    SyncRequest rq;

    rq.set_repo(repo);

    SyncReply rep = service_base::send_data<SyncRequest, SyncReply>(MessageType::Sync, rq);

    std::cout<<(rep.ok()?"success":"failed")<<std::endl;
    return;

}
