#include "package_service.h"
#include "global.h"
std::map<std::string, std::vector<package>> package_service::pull(const std::string &branch)
{
    std::map<std::string,std::vector<package>> result;

    for(auto repo : Global::tree.repos()){

        result.emplace(repo, Global::tree.get_pkgs(branch, repo));

    }
    return result;

}

bool package_service::sync(const std::string &repo)
{
    if(Global::isSync){
        return false;
    }
    Global::tree.sync(repo);
    Global::isSync = true;
    return true;
}

std::set<branch_t> package_service::branches()
{
    return Global::tree.branches();
}
