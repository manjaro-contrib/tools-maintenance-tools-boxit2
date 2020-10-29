#pragma once
#include "package_source.h"
#include <string>
#include <vector>
#include "package.h"

class repo_source: public package_source
{
public:
    struct endpoint {
        std::string host;
        int port;
        std::string target;
    };

    repo_source(const std::string& name, const endpoint& ep);
    repo_source() = default;

private:
    endpoint m_ep;
    std::string name;

    // package_source interface
public:
    void download_to_pool(const std::string &package_name) override;
    std::vector<package> get_avaiable_packages() override;
};
