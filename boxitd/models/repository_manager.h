#pragma once

#include "BS_thread_pool.hpp"
#include "commands/command.h"
#include "models/repository.h"
#include <filesystem>
#include <fstream>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>

namespace bxt::models {

class repository_manager {

    struct repository_cmp {
        bool operator()(std::shared_ptr<repository> x, std::shared_ptr<repository> y) const
        {
            return x->name() != y->name();
        }
    };

public:
    repository_manager(const std::string& yaml_config);
    virtual ~repository_manager();

    bool sync(const std::string& repo, const std::string& section);
    bool remove(const std::string& branch, const std::string& repo, const std::string& section_name, const package& package);
    void reload(const std::filesystem::path& yaml_config);

    std::set<std::string> branches() const;
    std::set<std::string> repos() const;

    std::ofstream overlay_file_stream(const std::string& filename);

private:
    void emplace_branch(const std::string& name, bool syncable);
    void emplace_repository(const std::string& branch, std::shared_ptr<repository> object);
    void push_command(std::shared_ptr<bxt::commands::command> command, bool wait = false);
    void fetch_from_yaml(const std::filesystem::path& filename);

private:
    std::set<std::string> m_branches;
    std::set<std::string> m_repositories;
    std::set<std::string> m_syncable_branches;
    std::set<std::string> m_global_ignores;

    std::filesystem::path m_directory;
    std::filesystem::path m_sync_directory;
    std::filesystem::path m_overlay_path;

    std::unordered_map<std::string, std::set<std::shared_ptr<repository>, repository_cmp>> m_table;

    std::atomic<bool> m_locked;
    BS::thread_pool m_command_pool;
};

}
