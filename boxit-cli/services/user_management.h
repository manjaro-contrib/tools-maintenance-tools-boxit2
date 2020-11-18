#pragma once
#include <string>
#include "service_base.h"
class user_management: public service_base
{
public:
    user_management();

    static bool add_user(const std::string& name,const std::string& password);
    static bool remove_user(const std::string& name);
};
