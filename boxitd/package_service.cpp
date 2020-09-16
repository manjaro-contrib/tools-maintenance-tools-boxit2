#include "package_service.h"
#include "global.h"
std::map<std::string,const std::vector<package>> package_service::pull(const std::string &branch)
{
    return Global::branches.at(branch).get_packages();
}
