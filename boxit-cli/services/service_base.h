#pragma once
#include "routes.h"
#include "client.h"
#include <global.h>
#include <iostream>
#include <protos/auth.pb.h>
#include <boost/asio.hpp>
#include <string>
#include <utils/secret.h>

static inline std::string get_password(){
    std::string password;
    secret sct = secret::lookup(Global::settings["username"].as<std::string>());
    if(sct.m_name.empty()){
        std::string password = getpass(("["+Global::settings["username"].as<std::string>()+"] password: ").c_str());
        sct.m_name = Global::settings["username"].as<std::string>();
        sct.m_password = password;
        if(!sct.store()){
            std::cout<<"Can't store secret in a keychain\n";
        }
    } else {
        password = sct.m_password;
    }
    return password;
}

class service_base
{
public:
    service_base();

    static std::string get_version(){
        boost::asio::streambuf in_buffer, out_buffer;
        std::ostream output(&out_buffer);
        std::istream input(&in_buffer);

        output<<MessageType::Version;

        client::send(in_buffer,out_buffer);

        std::string result;

        input >> result;

        return result;
    }

protected:
    template<class TRequest,class TReply>
    static TReply send_data(MessageType type, const TRequest& req){
        boost::asio::streambuf in_buffer, out_buffer;
        std::ostream output(&out_buffer);
        std::istream input(&in_buffer);

        output<<int(type);

        AuthRequest auth_rq;

        auth_rq.set_name(Global::settings["username"].as<std::string>());
        auth_rq.set_password(get_password());

        auth_rq.SerializeToOstream(&output);
        req.SerializeToOstream(&output);


        client::send(in_buffer,out_buffer);


        TReply repl;

        repl.ParseFromIstream(&input);

        return repl;

    }
    template<class TRequest>
    static void connect(MessageType type,
                        const TRequest& request,
                        std::function<void(std::istream&)> callback)
    {

    }

};
