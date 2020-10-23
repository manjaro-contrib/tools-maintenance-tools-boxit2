#include "package_tree.h"

package_tree::package_tree()
{

}

bool package_tree::sync(const std::string &repo)
{
    m_branches.at("unstable").sync(repo);
    return true;
}

void package_tree::add_branch(const std::string &name)
{

}

void package_tree::add_repo(const std::string &name)
{

}
