#pragma once
#include <string>
class user_management
{
public:
    user_management();

    static void add_user(const std::string& name,const std::string& password);
};
