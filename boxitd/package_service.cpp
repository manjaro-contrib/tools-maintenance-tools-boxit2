#include "package_service.h"
#include "global.h"
std::map<std::string,const std::vector<package>> package_service::pull(const std::string &branch)
{
//    return Global::branches.at(branch).get_packages();
}

bool package_service::sync(const std::string &repo)
{
    if(Global::isSync){
        return false;
    }
//    Global::branches.at("unstable").sync();
    Global::isSync = true;
    return true;
}
