#pragma once
#include <functional>
#include <map>
#include "auth_controller.h"
#include "user_controller.h"
#include "package_controller.h"
#include "routes.h"

class router {
private:

    template<class TRequest, class TReply>
    static std::function<void (std::istream&, std::ostream&)> streamify( TReply func(const TRequest&)){

        return [=](std::istream& istream, std::ostream& ostream){
            TRequest req;
            req.ParseFromIstream(&istream);

            TReply reply = func(req);
            reply.SerializeToOstream(&ostream);
        };
    }


    static std::function<void (std::istream&, std::ostream&)> authorizify(
            void func(std::istream&, std::ostream&), int code){

        return [=](std::istream& stream, std::ostream& ostream){
            std::string token;
            stream>>token;


        };
    }

public:
    inline static const std::map<int, std::function<void (std::istream&,std::ostream&)>> routes = {
    {MessageType::Auth, streamify(&auth_controller::authorize)},
    {MessageType::AddUser, streamify(&user_controller::add_user)},
    {MessageType::RemoveUser, streamify(&user_controller::remove_user)},
    {MessageType::Pull, streamify(&package_controller::pull)},
    {MessageType::Sync, streamify(&package_controller::sync)},
    {MessageType::PullBranches, streamify(&package_controller::pull_branches)},
    {MessageType::Snap, streamify(&package_controller::snap)}
};

};
