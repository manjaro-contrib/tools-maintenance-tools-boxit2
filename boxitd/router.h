#pragma once
#include <functional>
#include <map>
#include "auth_controller.h"
#include "user_controller.h"
#include "package_controller.h"

enum MessageType{
    Push = 0,
    Pull = 1,
    Auth = 2,
    AddUser = 3,
    RemoveUser = 4,
};

class router {
private:

    template<class TRequest, class TReply>
    static std::function<void (std::istream&, std::ostream&)> streamify( TReply func(const TRequest&)){

        return [=](std::istream& stream, std::ostream& ostream){
            TRequest req;
            req.ParseFromIstream(&stream);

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
    {MessageType::Pull, streamify(&package_controller::pull)}
};

};
