#include "package_tree.h"
#include <boost/filesystem.hpp>
#include <boost/range/iterator_range.hpp>
#include <thread>
#include <chrono>
#include "global.h"

package_tree::package_tree()
{

    m_sources["core"].emplace_back(
                std::make_unique<repo_source>(
                    repo_source::endpoint{
                        "mirror.yandex.ru",
                        80,
                        "/archlinux/core/os/x86_64/"
                    }));
}

void package_tree::sync()
{
    for (auto& branch : m_syncable_branches){
        for( auto& [repo, sources] : m_sources ){
            for( auto& source : sources){

                download_pkgs(branch, repo, source.get());

            }
        }
    }
}

void package_tree::snap(const branch_t &source_branch,
                        const branch_t &target_branch,
                        const repo_t &repo,
                        std::vector<std::string> ignore_pkg_names)
{

}

void package_tree::sync(const std::string &repo)
{
    if(!m_repos.contains(repo)){
        return;
    }
    for (auto& branch : m_syncable_branches){
        auto& sources = m_sources[repo];
        for( auto& source : sources){
            download_pkgs(branch, repo, source.get());
        }
    }
}

void package_tree::add_branch(const std::string &name)
{
    m_branches.emplace(name);
    for(auto& repo : m_repos) {
        update_entries(name, repo);
    }
}

void package_tree::add_repo(const std::string &name)
{
    m_repos.emplace(name);

    for(auto& br : m_branches) {
        update_entries(br,name);
    }
}

double_map<branch_t, repo_t, std::vector<package> > package_tree::table() const
{
    return m_table;
}

void package_tree::download_pkgs(branch_t branch, repo_t repo, package_source *source)
{
    using namespace std::chrono_literals;

    auto relative_pool = boost::filesystem::relative(Global::pool_path, branch+"/"+repo+"/").string();
    auto packages = source->get_avaiable_packages();

    for(auto& package : packages){
        std::this_thread::sleep_for(2s);

        if(!boost::filesystem::exists(relative_pool+"/"+package.m_file_name)){
            source->download_to_pool(package.m_file_name);
        }

        if(!boost::filesystem::exists(branch+"/"+repo+"/"+package.m_file_name)){
            boost::filesystem::create_symlink(relative_pool+"/"+package.m_file_name,
                                              branch+"/"+repo+"/"+package.m_file_name);
        }
        m_table[branch][repo].emplace_back(package);
    }
}

void package_tree::update_entries(branch_t br, repo_t repo)
{
    m_table.emplace(br,repo, std::vector<package>());
    if (boost::filesystem::exists(br+"/"+repo)){
        m_table[br][repo].clear();

        for(auto file : boost::make_iterator_range(boost::filesystem::directory_iterator(br+"/"+repo+"/"),{})){
            package pkg;
            pkg.m_file_name = file.path().filename().string();
            m_table[br][repo].push_back(pkg);
        }

    }
}
