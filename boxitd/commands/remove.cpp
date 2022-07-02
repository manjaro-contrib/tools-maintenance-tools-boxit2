#include "remove.h"
#include "commands/command.h"
#include "plog/Log.h"
#include <filesystem>
#include <fmt/color.h>

namespace bxt::commands {

remove::remove(remove_options& parameters)
    : command(parameters)
    , m_remove_list(parameters.remove_list)
    , m_section_name(parameters.section_name)
{
}

void remove::execute()
{
    auto section_ptr = search_section(m_section_name);

    if (section_ptr == nullptr) {

        PLOGE << fmt::format("\n\t-> No such section '{}' in repository '{}/{}'\n",
            m_section_name, m_branch_name, m_repository->name());

        return;
    }

    for (const auto& remove_pkg : m_remove_list) {

        if (section_ptr->packages().contains(remove_pkg)) {

            auto package_pool_location = m_pool_directory / remove_pkg.filename();
            auto signature_pool_location = m_pool_directory / (remove_pkg.filename() + ".sig");

            auto package_symlink_location = section_ptr->directory() / remove_pkg.filename();
            auto signature_symlink_location = section_ptr->directory() / (remove_pkg.filename() + ".sig");

            PLOGD << fmt::format("\n\t-> Removing the '{0}' package under the '{3}/{1}' section in the '{2}/{3}' repository\n",
                remove_pkg.name(), section_ptr->name(), m_branch_name, m_repository->name());

            section_ptr->remove_package(remove_pkg);

            remove_file(package_symlink_location);
            remove_file(signature_symlink_location);
            remove_file(package_pool_location);
            remove_file(signature_pool_location);
        }
    }

    auto database_path = section_ptr->directory() / (m_repository->name() + ".db.tar.xz");

    std::vector<std::string> args;

    args.emplace_back(database_path);

    for (const auto& pkg : m_remove_list) {
        args.emplace_back(pkg.name());
    }

    repository_script("repo-remove", args);
}

std::shared_ptr<models::rsection> remove::search_section(const std::string& section_name)
{
    for (const auto& section : m_repository->root()->childs()) {
        if (section->name() == section_name)
            return section;
    }

    return nullptr;
}

void remove::remove_file(const std::filesystem::path& filepath)
{
    if (!std::filesystem::exists(filepath) && !std::filesystem::is_symlink(filepath)) {

        PLOGE << fmt::format("\n\t-> No such file '{}' at '{}'\n",
            filepath.filename().string(), filepath.parent_path().string());

        return;
    }

    PLOGD << fmt::format("\n\t-> Removing {} '{}' at '{}'\n",
        std::filesystem::is_symlink(filepath) ? "symlink" : "file",
        filepath.filename().string(),
        filepath.parent_path().string());

    std::filesystem::remove(filepath);
}

}
