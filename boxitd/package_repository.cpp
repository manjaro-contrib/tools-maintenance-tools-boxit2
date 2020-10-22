#include "package_repository.h"
#include <filesystem>
#include <boost/filesystem.hpp>
#include "global.h"


#include <thread>
#include <chrono>
using namespace std::chrono_literals;

package_repository::package_repository(const std::string& path, const std::string &name)
    :m_path(path), m_name(name)
{
    if(!boost::filesystem::exists(m_path+"/"+m_name)){
        boost::filesystem::create_directories(path+"/"+m_name);
        return;
    }

    for (auto& it : boost::filesystem::directory_iterator(m_path+"/"+m_name)){
        m_packages.emplace_back(package{it.path().filename().string()});
    }
}

void package_repository::sync()
{
    auto relative_pool = boost::filesystem::relative(Global::pool_path, m_path+"/"+m_name+"/").string();

    for(auto& source: m_sources){

        auto packages = source->get_avaiable_packages();

        for(auto& package : packages){
            std::this_thread::sleep_for(2s);

            if(!boost::filesystem::exists(relative_pool+"/"+package.m_file_name)){
                source->download_to_pool(package.m_file_name);
            }

            if(!boost::filesystem::exists(m_path+"/"+m_name+"/"+package.m_file_name)){
                boost::filesystem::create_symlink(relative_pool+"/"+package.m_file_name,
                                                  m_path+"/"+m_name+"/"+package.m_file_name);
            }
            m_packages.emplace_back(package);
        }

    }
}

std::vector<std::shared_ptr<package_source> > package_repository::sources() const
{
    return m_sources;
}

void package_repository::set_sources(const std::vector<std::shared_ptr<package_source> > &sources)
{
    m_sources = sources;
}

std::vector<package> package_repository::packages() const
{
    return m_packages;
}
