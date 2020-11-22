#include "package_service.h"
#include "global.h"
std::map<std::string, std::set<package>> package_service::pull(const std::string &branch)
{
    std::map<std::string,std::set<package>> result;

    for(auto repo : Global::g_repository.repos()){

        result.emplace(repo, Global::g_repository.get_pkgs(branch, repo));

    }
    return result;

}

bool package_service::sync(const std::string &repo)
{
    if(Global::isSync){
        return false;
    }
    if(repo.empty()){
        Global::g_repository.sync();
    } else {
        Global::g_repository.sync(repo);
    }
    return true;
}

bool package_service::snap(const branch_t &from, const branch_t &to)
{
    for(const auto& repo:Global::g_repository.repos()){
        Global::g_repository.snap(from,to,repo,{});
    }
    return true;;
}

std::set<branch_t> package_service::branches()
{
    return Global::g_repository.branches();
}
