#pragma once
#include <SQLiteCpp/Database.h>
#include <string>
#include <map>
#include "package_tree.h"
#include "repo_source.h"
namespace Global {

    static SQLite::Database s_db("test.db",SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE);

    static const std::string pool_path = "./pool/";

    static inline const std::map<std::string,package_tree> branches = {
        {"unstable", package_tree(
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
