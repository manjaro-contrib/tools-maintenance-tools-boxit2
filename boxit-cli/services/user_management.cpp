#include "user_management.h"
#include <protos/user.pb.h>
user_management::user_management():service_base()
{

}

bool user_management::add_user(const std::string &name, const std::string &password)
{
    AddUserRequest rq;

    rq.set_name(name);
    rq.set_password(password);

    OkReply reply = service_base::send_data<AddUserRequest, OkReply>(MessageType::AddUser, rq);

    return reply.ok();
}

bool user_management::remove_user(const std::string &name)
{
    RemoveUserRequest request;

    request.set_name(name);

    OkReply reply = service_base::send_data<RemoveUserRequest, OkReply>(MessageType::RemoveUser, request);

    return reply.ok();

}
