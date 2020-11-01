#pragma once
#include "package_source.h"
#include <string>
#include <vector>
#include "package.h"

#include <boost/asio.hpp>
#include <boost/beast/ssl.hpp>


class repo_source: public package_source
{
public:
    struct endpoint {
        std::string host;
        int port;
        std::string target;
    };

    repo_source(const std::string& name, const endpoint& ep);
    repo_source();

private:
    endpoint m_ep;
    std::string name;
    boost::asio::ssl::context m_ctx;

    // package_source interface
public:
    void download_to_pool(const std::string &package_name) override;
    std::vector<package> get_avaiable_packages() override;
};

class repo_source_factory: public package_source_factory {
public:
    virtual package_source create_from_node(const YAML::Node &) override;
};
