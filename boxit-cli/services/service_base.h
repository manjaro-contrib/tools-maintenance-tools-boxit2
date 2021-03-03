#pragma once
#include <memory>
#include <grpc++/grpc++.h>
#include <global.h>
#include <utils/secret.h>
#include <fmt/format.h>
static inline std::string get_password(){
    std::string password;
    auto sct = secret::lookup(global::settings.get<std::string>("username").value_or(""));
    if(!sct.has_value()){
        sct = std::make_optional(secret());
        sct->m_name = global::settings.get<std::string>("username").value();
        sct->m_password = getpass(fmt::format("[{}] password: ", sct->m_name).c_str());
        password = sct->m_password;
        if(!sct->store()){
            std::cout<<"Can't store secret in a keychain\n";
        }
    } else {
        password = sct->m_password;
    }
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
    std::shared_ptr<grpc::ClientContext> context() const{
        std::shared_ptr<grpc::ClientContext> ctx(new grpc::ClientContext);

        ctx->AddMetadata("username", global::settings.get<std::string>("username").value());
        ctx->AddMetadata("password", get_password());

        return ctx;
    }
    std::unique_ptr<typename TService::Stub> m_stub;

};
