#pragma once
#include <SQLiteCpp/Database.h>
#include <string>
#include <map>
#include <models/packages/package_repository.h>
#include <models/packages/sources/repo_source.h>
#include <utils/settings_manager.h>
#include <utils/file_watcher.h>
#include <filesystem>

namespace Global {

    inline file_watcher g_watcher;

    inline settings_manager g_manager("config.yml");

    inline SQLite::Database s_db("database.sqlite",SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE);

    inline const std::filesystem::path pool_path = "pool/";

    inline package_repository g_repository(load_from_yaml("repositories.yml"));

    inline std::atomic<bool> isSync = false;
}
