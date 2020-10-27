#include "package_service.h"
#include "global.h"
std::map<std::string, std::vector<package>> package_service::pull(const std::string &branch)
{
    std::map<std::string,std::vector<package>> result;
    auto table = Global::tree.table();

    for(auto repo : table.column_names()){

        auto pkgname = table[branch][repo];
        result[repo] = pkgname;

    }
    return result;

}

double_map<branch_t, repo_t, std::vector<package> > package_service::pull()
{
    return Global::tree.table();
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
