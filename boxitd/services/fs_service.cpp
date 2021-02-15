#include "fs_service.h"
#include <global.h>
#include <fstream>
#include <boost/log/trivial.hpp>
fs_service::fs_service()
{

}

std::set<branch_t> fs_service::get_branches()
{
    return global::repository.branches();
}

std::set<repo_t> fs_service::get_repos(const branch_t &branch) ///TODO: check permissions
{
    return global::repository.repos();
}

std::set<package> fs_service::get_packages(const branch_t &branch, const repo_t &repo)
{
    return global::repository.get_pkgs(branch,repo);
}

bool fs_service::write(const branch_t &branch, const repo_t &repo, const package &pkg, off_t offset, std::istream &data)
{
    BOOST_LOG_TRIVIAL(info) << "Started writing " << pkg.filename();
    auto stream = global::repository.package_stream(branch,repo, pkg);

    stream.seekp(offset);

    for(char c; data.get(c); ){
        stream << c;




    }





    return true;
}

std::ostream fs_service::read(const package &pkg)
{

}
