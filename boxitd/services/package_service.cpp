#include "package_service.h"
#include "global.h"
std::map<std::string, std::set<package>> package_service::pull(const std::string &branch)
{
    std::map<std::string,std::set<package>> result;

    for(auto repo : global::repository.repos()){

        result.emplace(repo, global::repository.get_pkgs(branch, repo));

    }
    return result;

}

bool package_service::sync(const std::string &repo)
{

    if(repo.empty()){
        global::repository.sync();
    } else {
        global::repository.sync(repo);
    }
    return true;
}

bool package_service::snap(const branch_t &from, const branch_t &to)
{
    for(const auto& repo:global::repository.repos()){
        global::repository.snap(from,to,repo,{});
    }
    return true;;
}

std::set<branch_t> package_service::branches()
{
    return global::repository.branches();
}
