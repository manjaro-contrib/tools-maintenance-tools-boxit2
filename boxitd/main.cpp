#include <boost/asio.hpp>
#include "boost/log/trivial.hpp"
#include "boost/log/utility/setup.hpp"
#include "server.h"
#include <iostream>
#include "global.h"
#include <filesystem>
#include <utils/file_watcher.h>
void initdb(SQLite::Database& db){
    db.exec(
                "CREATE TABLE IF NOT EXISTS users (name string, password string);");
}

void setupwatcher(file_watcher& watcher){
    watcher.add_watch(std::filesystem::absolute("config.yml"),[](inotify_event* e){
        if(e->mask & IN_MODIFY){
            BOOST_LOG_TRIVIAL(info) << "Reloading config...";

            Global::g_manager.reload();

            Global::g_repository = load_from_yaml("./repositories.yml");
        }
    });

    watcher.add_watch(std::filesystem::absolute("repositories.yml"),[](inotify_event* e){
        if(e->mask & IN_MODIFY){
            BOOST_LOG_TRIVIAL(info) << "Reloading repositories...";

            Global::g_repository = load_from_yaml("./repositories.yml");
        }
    });
}

int main()
{
    boost::log::add_common_attributes();
    boost::log::add_console_log(
                std::cout,
                boost::log::keywords::format = "[%TimeStamp%][%Severity%]: %Message%",
                boost::log::keywords::auto_flush = true
            );
    try
    {
        if(!std::filesystem::exists(Global::pool_path)){
            std::filesystem::create_directories(Global::pool_path);
        }

        initdb(Global::s_db);

        Global::g_repository.add_branch("unstable",true);
        Global::g_repository.add_branch("testing");
        Global::g_repository.add_branch("stable");


        setupwatcher(Global::g_watcher);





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
