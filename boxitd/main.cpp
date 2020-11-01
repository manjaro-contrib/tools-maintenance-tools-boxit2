#include <boost/asio.hpp>
#include <boost/filesystem.hpp>
#include "boost/log/trivial.hpp"
#include "boost/log/utility/setup.hpp"
#include "server.h"
#include <iostream>
#include "global.h"

int main()
{
    boost::log::add_common_attributes();
    boost::log::add_console_log(
           std::cout,
           boost::log::keywords::format = "[%TimeStamp%][%Severity%]:  %Message%",
           boost::log::keywords::auto_flush = true
       );
    try
    {
        if(!boost::filesystem::exists(Global::pool_path)){
            boost::filesystem::create_directories(Global::pool_path);
        }


        Global::tree.add_branch("unstable",true);

        Global::tree.add_repo("core");
        Global::tree.add_repo("community");
        Global::tree.add_repo("multilib");
        Global::tree.add_repo("extra");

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
