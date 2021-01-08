#include <boost/asio.hpp>
#include "boost/log/trivial.hpp"
#include "boost/log/utility/setup.hpp"
#include "server.h"
#include <iostream>
#include "global.h"
#include <filesystem>
#include <utils/file_watcher.h>
#include <utils.h>
#include <services/user_service.h>
#include <services/permissions_service.h>
void setup_db(SQLite::Database& db){
    db.exec(
                "CREATE TABLE IF NOT EXISTS users (name string PRIMARY KEY, password string);"
                "CREATE TABLE IF NOT EXISTS permissions (name string PRIMARY KEY REFERENCES users(name), "
                                                        "permission string);");

    SQLite::Statement st(db, "select count(*) from users");
    if(st.executeStep()){
        if(st.getColumn(0).getInt()==0){
            user_service::add_user("BoxItAdmin", utils::sha256("ILikeCookies"));
            permissions_service::add_permission("BoxItAdmin", {"*"});
        }
    }
}

void setup_watcher(file_watcher& watcher){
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

void setup_logger(){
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

}
int main()
{

    try
    {
        setup_logger();
        setup_db(global::database);
        setup_watcher(global::watcher);

        boost::asio::io_context io_context;

        server server(io_context,
                      global::settings_manager.get<int>("port").value_or(5000));

        server.start();
    }
    catch (std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
