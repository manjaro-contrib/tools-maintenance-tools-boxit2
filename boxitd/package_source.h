#pragma once
#include <string>
#include <vector>
#include "package.h"
class package_source
{
public:
    package_source() = default;
    virtual ~package_source() = default;
    virtual void download_to_pool(const std::string& package_name) = 0;
    virtual std::vector<package> get_avaiable_packages() = 0;
};


#include <memory>
using package_source_ptr = std::unique_ptr<package_source>;
