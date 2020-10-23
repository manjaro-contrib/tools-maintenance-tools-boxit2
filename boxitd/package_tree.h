#pragma once
#include <map>
#include <string>
#include <memory>
#include "repo_source.h"
#include "package_branch.h"
#include "double_map.h"
class package_tree
{
public:
    package_tree();

    bool sync(const std::string& repo);

    void add_branch(const std::string& name);
    void add_repo(const std::string& name);

private:
    std::map<std::string,package_branch> m_branches = {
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
    /* +-------------+------+-----------+-----
     * | branch\repo | core | community | ...
     * +-------------+------+-----------+-----
     * |   unstable  | pkgs |   pkgs    | ...
     * +-------------+------+-----------+-----
     * |   testing   | pkgs |   pkgs    | ...
     * +-------------+------+-----------+-----
     * |    ...      | ...  |   ...     | ...
     * +-------------+------+-----------+-----
    */
    double_map<std::string, std::string, std::vector<package>> m_table;
};
