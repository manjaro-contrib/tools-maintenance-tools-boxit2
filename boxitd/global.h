#pragma once
#include <SQLiteCpp/Database.h>
#include <string>
#include <map>
#include <models/packages/package_repository.h>
#include <models/packages/sources/repo_source.h>
#include <settings_manager.h>
#include <utils/file_watcher.h>
#include <filesystem>
#include <boost/log/trivial.hpp>

class initializer {
    void setup_db(SQLite::Database& db);
    void setup_watcher(file_watcher& watcher);
    void setup_logger();
    
public:
    initializer();
};

namespace global {
    
    inline SQLite::Database database("database.sqlite",SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE);
    
    inline file_watcher watcher;

    
    inline initializer init;


    inline settings_manager settings_manager("config.yml");


    inline const std::filesystem::path pool_path = "pool/repo/";

    inline const std::filesystem::path overlay_path = "pool/overlay/";

    inline package_repository repository("repositories.yml");

}
