#pragma once
#include <string>
#include "service_base.h"
class package_management: public service_base
{
public:
    package_management();

    static void sync(const std::string &repo);
};
