#pragma once

#include <string>

namespace boxit2 {

class server {

public:
    server(int port = 5000);
    virtual ~server() = default;

    void run(bool use_ssl = false);

private:
    std::string load_cert(const std::string& key_cert_file);
private:
    int m_port;
};

}
