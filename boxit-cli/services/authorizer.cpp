#include "authorizer.h"
#include <routes.h>
#include <protos/auth.pb.h>
authorizer::authorizer()
{

}

std::string authorizer::authorize(const std::string &name, const std::string &pwdHash)
{
    AuthRequest rq;

    rq.set_name(name);
    rq.set_password(pwdHash);

//    AuthReply repl = service_base::send_data<AuthRequest, AuthReply>(Auth,rq);

    ///TODO
//    return repl.ok()?"true":"";
}
