#pragma once
#include <vector>
#include <string>
#include "package.h"
#include "package_source.h"
#include <memory>
class package_repository
{
public:
    package_repository(const std::string& path,const std::string& name);

    void sync();

    std::vector<std::shared_ptr<package_source> > sources() const;
    void set_sources(const std::vector<std::shared_ptr<package_source> > &sources);


    std::vector<package> packages() const;

private:
    std::string m_path;
    std::string m_name;
    std::vector<package> m_packages;
    std::vector<std::shared_ptr<package_source>> m_sources;
};
