#pragma once
#include <SQLiteCpp/Database.h>
#include <string>
#include <map>
#include <models/packages/package_repository.h>
#include <models/packages/sources/repo_source.h>
#include <utils/settings_manager.h>
#include <utils/file_watcher.h>
#include <filesystem>

namespace global {

    inline file_watcher watcher;

    inline settings_manager settings_manager("config.yml");

    inline SQLite::Database database("database.sqlite",SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE);

    inline const std::filesystem::path pool_path = "pool/";

    inline package_repository repository(load_from_yaml("repositories.yml"));

}
