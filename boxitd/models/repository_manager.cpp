#include "repository_manager.h"

#include "commands/command.h"
#include "commands/fetch_local.h"
#include "commands/remove.h"
#include "commands/synchronize.h"
#include "models/repository.h"

#include "global.h"
#include <filesystem>
#include <iostream>
#include <memory>
#include <mutex>
#include <plog/Log.h>
#include <yaml-cpp/yaml.h>

#include <commands/remove.h>
#include <global.h>

namespace bxt::models {
using bxt::commands::fetch_local;

repository_manager::repository_manager(const std::string& yaml_config)
    : m_directory(global::settings.get<std::string>("root").value_or("repository"))
    , m_sync_directory(m_directory / global::sync_path)
    , m_overlay_path(m_directory / global::overlay_path)
{
    reload(yaml_config);
}

repository_manager::~repository_manager()
{
    m_command_pool.wait_for_tasks();
}

bool repository_manager::sync(const std::string& repo, const std::string& section)
{
    if (m_locked)
        return false;

    m_locked = true;

    for (const auto& branch : m_syncable_branches) {
        for (auto iter : m_table[branch]) {

            if (iter->name() == repo) {

                auto sync_opts = bxt::commands::options {
                    .repository = iter,
                    .pool_directory = m_sync_directory,
                    .branch_name = branch,
                    .section_name = section
                };

                auto cmd = std::make_shared<bxt::commands::synchronize>(sync_opts);

                push_command(cmd, true);
            }
        }
    }

    m_locked = false;

    return true;
}

bool repository_manager::remove(const std::string& branch, const std::string& repo,
    const std::string& section_name, const package& package)
{

    if (!m_table.contains(branch)) {
        PLOGE << fmt::format("\n\t-> No such branch '{}'\n", branch);
    }

    for (auto& iter : m_table[branch]) {
        if (iter->name() == repo) {

            auto remove_opts = commands::remove_options {
                {
                    .repository = iter,
                    .pool_directory = m_sync_directory,
                    .branch_name = branch,
                    .section_name = section_name,
                },
                { package }
            };

            auto cmd = std::make_shared<bxt::commands::remove>(remove_opts);

            push_command(cmd);

            return true;
        }
    }

    return false;
}

void repository_manager::reload(const std::filesystem::path& yaml_config)
{
    m_directory = global::settings.get<std::string>("root").value_or("./repository");
    m_sync_directory = m_directory / global::sync_path;
    m_overlay_path = m_directory / global::overlay_path;

    if (!std::filesystem::exists(m_sync_directory)) {
        std::filesystem::create_directories(m_sync_directory);
    }

    if (!std::filesystem::exists(m_overlay_path)) {
        std::filesystem::create_directories(m_overlay_path);
    }

    fetch_from_yaml(yaml_config);
}

std::set<std::string> repository_manager::branches() const
{
    return m_branches;
}

std::set<std::string> repository_manager::repos() const
{
    return m_repositories;
}

std::ofstream repository_manager::overlay_file_stream(const std::string& filename)
{
    return std::ofstream { m_overlay_path / filename, std::ios::binary | std::ios::out | std::ios::app };
}

void repository_manager::emplace_branch(const std::string& name, bool syncable)
{
    m_branches.emplace(name);

    if (syncable) {
        m_syncable_branches.emplace(name);
    }
}

void repository_manager::emplace_repository(const std::string& branch, std::shared_ptr<repository> object)
{
    m_repositories.emplace(object->name());
    m_table[branch].emplace(object);

    auto fetch_opts = commands::options {
        object,
        m_sync_directory,
        branch,
        ""
    };

    auto cmd = std::make_shared<commands::fetch_local>(fetch_opts);

    push_command(cmd, true);
}

void repository_manager::push_command(std::shared_ptr<bxt::commands::command> command, bool wait)
{
    m_command_pool.push_task(std::bind(&bxt::commands::command::execute, command));

    if (wait) {
        m_command_pool.wait_for_tasks();
    }
}

void repository_manager::fetch_from_yaml(const std::filesystem::path& filename)
{
    m_branches.clear();
    m_table.clear();

    try {

        YAML::Node root_node = YAML::LoadFile(filename);

        auto branches = global::settings.get<std::vector<std::string>>("branches");

        for (const auto& branch : branches.value_or(std::vector<std::string>())) {

            for (const auto& repository_node : root_node) {
                auto name = repository_node["name"].as<std::string>();
                auto sections_node = repository_node["sections"];
                auto is_syncable = branch == "unstable" ? true : false;

                auto repository_ptr = std::make_shared<repository>(name, m_directory / branch);
                repository_ptr->fetch_from_yaml(sections_node);

                emplace_branch(branch, is_syncable);

                emplace_repository(branch, repository_ptr);
            }
        }

    } catch (YAML::Exception& exception) {
        PLOGE << fmt::format("No branches or repositories are configured, BoxIt2 server will be malfunctioned. Check your settings. Exception: {}",
            exception.what());
    }
}

} // namespace bxt::models
