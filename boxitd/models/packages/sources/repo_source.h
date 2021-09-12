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
        std::string string() const {return host+":"+std::to_string(port)+"/"+target;}
    };

    repo_source(const std::string& name, const endpoint& ep);
    repo_source();

    std::string name() const;
    void set_name(const std::string &value);

    struct endpoint get_endpoint() const;
    void set_endpoint(const endpoint &ep);

private:
    struct endpoint m_ep;
    std::string m_name;
    boost::asio::ssl::context m_ctx;
    void download(const std::string& req_path, const std::filesystem::path& path);
    std::atomic<uint8_t> count;

    // package_source interface
public:
    void download_to_pool(const std::string &package_name,const std::filesystem::path& pool) override;
    std::vector<package> get_avaiable_packages() override;


};

class repo_source_factory: public package_source_factory {
public:
    virtual package_source* create_from_node(const YAML::Node &) override;
};
