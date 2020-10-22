#pragma once
#include <SQLiteCpp/Database.h>
#include <string>
#include <map>
#include "package_branch.h"
#include "repo_source.h"
#include "boost/filesystem.hpp"
namespace Global {

    inline SQLite::Database s_db("test.db",SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE);

    inline const boost::filesystem::path pool_path = "pool/";

    inline std::map<std::string,package_branch> branches = {
        {"unstable", package_branch(
         "unstable", {
             {"core",
              {
                  std::make_shared<repo_source>(
                  repo_source::endpoint{
                      "mirror.yandex.ru",
                      80,
                      "/archlinux/core/os/x86_64/"
                  }
                  )
              }
             }
         })}
    };
}
