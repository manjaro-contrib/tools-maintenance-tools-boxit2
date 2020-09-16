#include <boost/asio.hpp>
#include "server.h"
#include <iostream>
#include "repo_source.h"
#include "package_repository.h"
#include <memory>
#include "global.h"

int main()
{
    try
    {

Global::branches;


        boost::asio::io_context io_context;
        server server(io_context);

        server.start();
    }
    catch (std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
