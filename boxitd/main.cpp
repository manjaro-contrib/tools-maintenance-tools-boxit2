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
        if(!boost::filesystem::exists(Global::pool_path)){
            boost::filesystem::create_directories(Global::pool_path);
        }


        Global::tree.add_branch("unstable");
        Global::tree.add_repo("core");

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
