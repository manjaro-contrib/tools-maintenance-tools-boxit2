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
