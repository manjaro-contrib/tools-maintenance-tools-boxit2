#pragma once
#include <SQLiteCpp/Database.h>
#include <string>
#include <map>
#include "package_tree.h"
#include "repo_source.h"
#include "boost/filesystem.hpp"
namespace Global {

    inline SQLite::Database s_db("test.db",SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE);

    inline const boost::filesystem::path pool_path = "pool/";

    inline package_tree tree;

    inline std::atomic<bool> isSync = false;
}
