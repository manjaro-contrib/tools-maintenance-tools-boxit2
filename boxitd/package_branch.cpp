#include "package_branch.h"
#include <algorithm>
#include <tuple>

package_branch::package_branch()
{

}

package_branch::package_branch(const std::string& branch, std::map<std::string, std::vector<std::shared_ptr<package_source>> > sources)
{
    for(auto& [repo, sources]: sources){
        m_tree.insert({repo, package_repository{branch, repo}});
        m_tree.at(repo).set_sources(sources);
    }
}

void package_branch::sync(const std::string &repo)
{
    if(repo.length()>0){
        m_tree.at(repo).sync();
    } else {
        for(auto& [key, value]: m_tree){
            value.sync();
        }
    }
}


std::vector<package> package_branch::get_packages(const std::string &repo_name) const
{
    return m_tree.at(repo_name).packages();
}

std::map<std::string,const std::vector<package> > package_branch::get_packages() const
{
    std::map<std::string,const std::vector<package> > result;

    std::transform(m_tree.begin(), m_tree.end(), std::inserter(result, result.begin()), [](auto p){
        return std::pair{p.first, p.second.packages()};
    });

    return result;
}
