#pragma once
#include <protos/user.pb.h>
#include <controllers/base_controller.h>

class user_controller: public base_controller
{
public:
    user_controller();

   static OkReply add_user(const AddUserRequest& req);

   static OkReply remove_user(const RemoveUserRequest& req);

};
