#include <boost/asio.hpp>
#include <boost/filesystem.hpp>
#include "boost/log/trivial.hpp"
#include "boost/log/utility/setup.hpp"
#include "server.h"
#include <iostream>
#include "global.h"

void initdb(SQLite::Database& db){
    db.exec(
                "CREATE TABLE IF NOT EXISTS users (name string, password string);");
}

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

        initdb(Global::s_db);

        Global::tree.add_branch("unstable",true);
        Global::tree.add_branch("testing");
        Global::tree.add_branch("stable");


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
