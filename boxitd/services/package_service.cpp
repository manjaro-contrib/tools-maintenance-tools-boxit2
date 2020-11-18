#include "package_service.h"
#include "global.h"
std::map<std::string, std::set<package>> package_service::pull(const std::string &branch)
{
    std::map<std::string,std::set<package>> result;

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
    if(repo.empty()){
        Global::tree.sync();
    } else {
        Global::tree.sync(repo);
    }
    return true;
}

bool package_service::snap(const branch_t &from, const branch_t &to)
{
    for(const auto& repo:Global::tree.repos()){
        Global::tree.snap(from,to,repo,{});
    }
    return true;;
}

std::set<branch_t> package_service::branches()
{
    return Global::tree.branches();
}
