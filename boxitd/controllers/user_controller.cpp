#include "user_controller.h"
#include <services/user_service.h>
user_controller::user_controller()
{

}

OkReply user_controller::add_user(const AddUserRequest& req)
{
    OkReply repl;
    repl.set_ok(
                user_service::add_user(req.name(),req.password())
                );
    return repl;
}

OkReply user_controller::remove_user(const RemoveUserRequest &req)
{
    OkReply repl;

    repl.set_ok(
                user_service::remove_user(req.name())
                );

    return repl;
}
