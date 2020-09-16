#pragma once
#include <string>
#include <vector>
#include "package.h"
class package_source
{
public:
    virtual void download_to_pool(const std::string& package_name) = 0;
    virtual std::vector<package> get_avaiable_packages() = 0;
};
