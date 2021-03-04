#include "secret.h"


bool secret::store()
{
    GError* err = nullptr;
    secret_password_store_sync(&PASSWORD_SCHEMA,SECRET_COLLECTION_DEFAULT,"BoxIt2 password",m_password.c_str(),nullptr,&err,"username", m_name.c_str(), nullptr);

    if(err!=nullptr){
        //can't store for some reason
        g_error_free(err);
        return false;
    }

    return true;

}

std::optional<secret> secret::lookup(const std::string &name)
{
    GError* err = nullptr;

    auto pwd = secret_password_lookup_sync(&PASSWORD_SCHEMA,nullptr, &err, "username", name.c_str(), nullptr);

    if(err!=nullptr){
        return {};
    }
    if(pwd==nullptr){
        return {};
    }

    return secret {
        .m_name=name,
        .m_password=std::move(pwd)
    };
    
}

bool secret::remove(const std::string& name)
{
    GError* err = nullptr;

    auto removed = secret_password_clear_sync(&PASSWORD_SCHEMA,nullptr, &err, "username", name.c_str(), nullptr);
    
    return err == nullptr && removed;
}
