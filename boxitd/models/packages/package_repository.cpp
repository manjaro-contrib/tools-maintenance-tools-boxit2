#include "package_repository.h"
#include <boost/range/iterator_range.hpp>
#include <boost/log/trivial.hpp>
#include <boost/process.hpp>
#include <thread>
#include <chrono>
#include <archive_reader.hpp>
#include <utils/pacman_db_parser.h>
#include "global.h"

package_repository::package_repository()
{
}

void package_repository::sync()
{
    for (auto& branch : m_syncable_branches){

#pragma omp parallel for
        for( std::size_t i = 0; i < m_sources.size(); i++){

            auto it = m_sources.begin();
            std::advance(it, i);

            auto& [repo, sources] = *it;

                    BOOST_LOG_TRIVIAL(info) << "Started synchronizing \""<< repo << "\" ("<<sources.size()<<" sources)";
                    for( auto& source : sources){
                download_pkgs(branch, repo, source.get());
            }
            BOOST_LOG_TRIVIAL(info) << "Synchronization of \"" << repo << "\" is done";
        }
    }
}

void package_repository::sync(const std::string &repo)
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

void package_repository::snap(const branch_t &source_branch,
                              const branch_t &target_branch,
                              const repo_t &repo,
                              const std::vector<std::string> &ignore_pkg_names)
{
    if(!m_branches.contains(source_branch)){
        return;
    }

    for(auto& file : boost::make_iterator_range(std::filesystem::directory_iterator("./"+target_branch+"/"+repo),{})){
        std::filesystem::remove(file);
    }


    std::filesystem::copy("./"+source_branch+"/"+repo+"/", "./"+target_branch+"/"+repo+"/",std::filesystem::copy_options::recursive|std::filesystem::copy_options::copy_symlinks);

    if(m_branches.contains(target_branch)){
        m_table[target_branch][repo].clear();

    }
    update_entries(target_branch, repo);

}


void package_repository::add_branch(const std::string &name, bool syncable)
{
    m_branches.emplace(name);
    for(auto& repo : m_repos) {
        update_entries(name, repo);
    }
    if(syncable){
        m_syncable_branches.emplace(name);
    }
}

void package_repository::add_repo(const std::string &name)
{
    m_repos.emplace(name);

    for(auto& br : m_branches) {
        update_entries(br,name);
    }
}

void package_repository::add_source(const repo_t &repo,package_source_ptr ptr)
{
    m_sources[repo].emplace_back(std::move(ptr));
}

std::set<package> package_repository::get_pkgs(const branch_t &branch, const repo_t &repo)
{
    if(m_branches.contains(branch) && m_repos.contains(repo)){
        return {m_table[branch][repo].begin(), m_table[branch][repo].end()};
    } else {
        return {};
    }

}
void package_repository::download_pkgs(branch_t branch, repo_t repo, package_source *source)
{
    using namespace std::chrono_literals;
    namespace bp = boost::process;

    auto relative_pool = std::filesystem::relative(global::pool_path, branch+"/"+repo+"/").string();
    auto packages = source->get_avaiable_packages();

    for(auto& package : packages){
        std::this_thread::sleep_for(2s);

        if(!std::filesystem::exists(relative_pool+"/"+package.m_file_name)){
            source->download_to_pool(package.m_file_name);
        }

        if(!std::filesystem::exists(branch+"/"+repo+"/"+package.m_file_name)){
            std::filesystem::create_symlink(relative_pool+"/"+package.m_file_name,
                                            branch+"/"+repo+"/"+package.m_file_name);
        }
        m_table[branch][repo].emplace(package);
        boost::process::spawn(bp::search_path("repo-add"), "./"+branch+"/"+repo+"/"+repo+".db.tar.gz", branch+"/"+repo+"/"+package.m_file_name,
                              bp::std_err > bp::null, bp::std_out > bp::null);
    }
}



void package_repository::update_entries(const branch_t& br,const repo_t& repo)
{
    m_table.emplace(br,repo, std::set<package>());
    if (std::filesystem::exists(br+"/"+repo)){
        if(std::filesystem::exists("./"+br+"/"+repo+"/"+repo+".db.tar.gz")){

            moor::ArchiveReader reader("./"+br+"/"+repo+"/"+repo+".db.tar.gz");
            auto data = reader.ExtractNext();

            while(data.first.length() > 0)
            {

                if(boost::ends_with(data.first, "/desc")){

                    pacman_db_parser parser{{reinterpret_cast<char*>(data.second.data())}};

                    m_table[br][repo].emplace(package{
                                                  parser["FILENAME"]
                                              });
                }
                data = reader.ExtractNext();
            }
        }
    } else {
        std::filesystem::create_directories(br+"/"+repo);
    }
}

package_repository load_from_yaml(const std::filesystem::path &filename)
{
    package_repository result;
    auto node = YAML::LoadFile(filename);

    auto branches = global::settings_manager.get<std::vector<std::string>>("branches");

    for(auto branch : branches.value_or(std::vector<std::string>())){
        if(branch=="unstable"){
            result.add_branch(branch,true);
        }
        result.add_branch(branch);
    }

    for (const auto &repo : node){

        result.add_repo(repo.first.as<std::string>());

        for (const auto& source : repo.second["sources"]){
            if(source["type"].as<std::string>()=="repository"){
                result.add_source(repo.first.as<std::string>(),
                                  std::unique_ptr<package_source>(repo_source_factory().create_from_node(source)));
            }
        }
    }
    if(result.repos().size()==0 || result.branches().size()==0){
        BOOST_LOG_TRIVIAL(warning) << "No branches or repositories are configured, boxit server will be malfunctioned. Check your settings.";
    }
    return result;
}
