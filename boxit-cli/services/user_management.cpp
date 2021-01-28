#include "user_management.h"
#include <protos/user.pb.h>
user_management::user_management(std::shared_ptr<grpc::ChannelInterface> channel):service_base(channel)
{

}

bool user_management::add_user(const std::string &name, const std::string &password)
{
    AddUserRequest rq;
    Empty rp;
    grpc::ClientContext ctx;

    rq.set_name(name);
    rq.set_password(password);



   auto status = m_stub->AddUser(&ctx, rq, &rp);
   std::cout<<"user added " << status.ok();
   return status.ok();
}

bool user_management::remove_user(const std::string &name)
{
    RemoveUserRequest request;
    Empty rp;
    grpc::ClientContext ctx;


    request.set_name(name);

    return m_stub->RemoveUser(&ctx, request, &rp).ok();

}
