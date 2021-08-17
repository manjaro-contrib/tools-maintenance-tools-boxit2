#pragma once

class ssl_server{

public:
    ssl_server(int port = 5000)
    :m_port(port){}


    void start();
private:
    int m_port;
};
