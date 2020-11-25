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

            global::settings_manager.reload();

            global::repository.reload("./repositories.yml");
        }
    });

    watcher.add_watch(std::filesystem::absolute("repositories.yml"),[](inotify_event* e){
        if(e->mask & IN_MODIFY){
            BOOST_LOG_TRIVIAL(info) << "Reloading repositories...";

            global::repository.reload("./repositories.yml");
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
    boost::log::add_file_log(
                "journal.log",
                boost::log::keywords::format = "[%TimeStamp%][%Severity%]: %Message%",
                boost::log::keywords::auto_flush = true);

    try
    {

        initdb(global::database);

        global::repository.add_branch("unstable",true);
        global::repository.add_branch("testing");
        global::repository.add_branch("stable");


        setupwatcher(global::watcher);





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
