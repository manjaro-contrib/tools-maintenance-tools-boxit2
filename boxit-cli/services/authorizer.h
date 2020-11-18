#pragma once
#include <string>
#include <services/service_base.h>
class authorizer: public service_base
{

    authorizer();

public:
static std::string authorize(const std::string& name,
                 const std::string& pwdHash);

};
