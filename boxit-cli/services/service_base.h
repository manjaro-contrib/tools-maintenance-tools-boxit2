#pragma once
#include <memory>
#include <grpc++/grpc++.h>
static inline std::string get_password(){
    std::string password;
//    secret sct = secret::lookup(global::settings["username"].as<std::string>());
//    if(sct.m_name.empty()){
//        std::string password = getpass(("["+global::settings["username"].as<std::string>()+"] password: ").c_str());
//        sct.m_name = global::settings["username"].as<std::string>();
//        sct.m_password = password;
//        if(!sct.store()){
//            std::cout<<"Can't store secret in a keychain\n";
//        }
//    } else {
//        password = sct.m_password;
//    }
    return password;
}
template <typename TService>
class service_base
{
public:
    service_base(std::shared_ptr<grpc::ChannelInterface> channel)
        : m_stub( new typename TService::Stub(channel)){
    }

protected:
    std::unique_ptr<typename TService::Stub> m_stub;

};
