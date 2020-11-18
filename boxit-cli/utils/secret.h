#pragma once
#include <libsecret/secret.h>
#include <string>
struct secret
{

    std::string m_name;
    std::string m_password;

    bool store();
    static secret lookup(const std::string& name);
private:
    constexpr static const SecretSchema PASSWORD_SCHEMA = {
        .name = "org.manjaro.BoxIt2.Password",
        .flags = SECRET_SCHEMA_NONE,
        .attributes = {
            {  "username", SECRET_SCHEMA_ATTRIBUTE_STRING },
        }
    };
};
