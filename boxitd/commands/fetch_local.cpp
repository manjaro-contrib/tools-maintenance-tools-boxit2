#include "fetch_local.h"
#include "utils/archive_reader.h"
#include "utils/pacman_db_parser.h"

#include <filesystem>
#include <fmt/core.h>
#include <plog/Log.h>

namespace bxt::commands {

fetch_local::fetch_local(options& parameters)
    : command(parameters)
{
}

void fetch_local::execute()
{
    PLOGD << fmt::format("\n\t-> Repository fetch start '{}/{}'\n", m_branch_name,
        m_repository->name());

    auto total_packages = 0;
    auto repository_root = m_repository->root();
    auto repository_name = m_repository->name();

    for (auto& section : repository_root->childs()) {

        auto section_name = section->name();

        PLOGD << fmt::format("\n\t-> Section '{}/{}/{}' fetch start\n", m_branch_name, repository_name, section_name);

        fetch_available_packages(section.get());

        auto section_pkg_count = section->packages().size();

        PLOGD << fmt::format("\n\t-> Section '{}/{}/{}' fetch end. Have packages {}\n",
            m_branch_name, repository_name, section_name, section_pkg_count);

        total_packages += section_pkg_count;
    }

    PLOGD << fmt::format("\n\t-> Repository fetch end '{}/{}'. Have total packages {}\n", m_branch_name,
        repository_name, total_packages);
}

void fetch_local::fetch_available_packages(models::rsection* section)
{
    auto section_directory = section->directory();
    auto database_path = section_directory / (m_repository->name() + ".db.tar.xz");
    auto section_name = section->name();
    auto repository_name = m_repository->name();

    if (std::filesystem::exists(section_directory)) {
        if (std::filesystem::exists(database_path) || std::filesystem::is_symlink(database_path)) {

            PLOGD << fmt::format("\n\t->  Database file for '{}/{}/{}' section found in '{}'. Reading...\n",
                m_branch_name, repository_name, section_name, database_path.string());

            archive_reader reader(database_path);

            for (const auto& entry : reader) {
                if (entry.path.ends_with("/desc")) {

                    std::vector<char> data = entry.data.read();
                    data.push_back(0);

                    pacman_db_parser parser { { reinterpret_cast<char*>(data.data()) } };

                    section->emplace_package(parser["FILENAME"]);
                }
            }

        } else {

            PLOGD << fmt::format("\n\t->  No such database file for '{}/{}/{}' section in '{}'\n",
                m_branch_name, repository_name, section_name, database_path.string());
        }

    } else {

        std::filesystem::create_directories(section_directory);
    }
}

}
