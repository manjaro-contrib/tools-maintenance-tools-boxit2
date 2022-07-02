#include "synchronize.h"

#include "package.h"
#include "utils/archive_reader.h"
#include "utils/downloader.h"
#include "utils/pacman_db_parser.h"
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fmt/color.h>
#include <vector>

namespace bxt::commands {

synchronize::synchronize(options& parameters)
    : command(parameters)
{
}

void synchronize::execute()
{
    auto start_command_time = std::chrono::steady_clock::now();

    PLOGD << fmt::format("\n\t-> Starting synchronization of '{}/{}' repository\n", m_branch_name,
        m_repository->name());

    auto repository_root = m_repository->root();

    for (auto& section : repository_root->childs()) {
        if (m_section_name == section->name()) {

            PLOGD << fmt::format("\n\t-> Starting synchronization of '{}/{}/{}' section\n",
                m_branch_name, m_repository->name(), section->name());

            auto available_packages = fetch_available_packages(section->url().toString(), section->name());

            auto downloaded_files = download_packages(available_packages, section.get());

            make_symlinks(downloaded_files, section->directory());

            generate_database(section.get());

            PLOGD << fmt::format("\n\t-> Section '{}/{}/{}' successfully synced\n",
                m_branch_name, m_repository->name(), section->name());
        }
    }

    auto end_command_time = std::chrono::steady_clock::now();
    auto elapced_time = std::chrono::duration_cast<std::chrono::microseconds>(end_command_time - start_command_time).count() / 1e+6;

    PLOGD << fmt::format("\n\t-> Repository '{}/{}' successfully synced after {} seconds\n",
        m_branch_name, m_repository->name(), std::to_string(elapced_time));
}

std::set<package> synchronize::fetch_available_packages(const std::string& url, const std::string& section_name)
{
    std::set<package> packages;

    auto database_url = url + m_repository->name() + ".db";
    unsigned short response_code;

    auto archive_data = bxt::utils::downloader::read(database_url, &response_code);

    if (archive_data.empty() || response_code != 200) {
        PLOGE << fmt::format("\n\t-> Failed to read database file for repository section '{}/{}/{}'\n",
            m_branch_name, m_repository->name(), section_name);

        return {};
    }

    archive_reader reader(archive_data.data(), archive_data.size());

    for (const auto& entry : reader) {
        if (entry.path.ends_with("/desc")) {

            std::vector<char> data = entry.data.read();
            data.push_back(0);

            pacman_db_parser parser { { reinterpret_cast<char*>(data.data()) } };

            packages.emplace(package { parser["FILENAME"] });
        }
    }

    return packages;
}

std::set<std::filesystem::path> synchronize::download_packages(const std::set<package>& packages, models::rsection* section)
{
    std::set<std::filesystem::path> result;

    utils::downloader downloader(m_pool_directory);

    for (const auto& pkg : packages) {

        auto package_url = section->url().toString() + pkg.filename();
        auto signature_url = package_url + ".sig";
        auto signature_filename = pkg.filename() + ".sig";

        if (section->ignores().contains(pkg.name())) {

            PLOGD << fmt::format("\n\t-> Package '{}' is in ignore list, skipping\n", pkg.name());

            continue;
        }

        if (!std::filesystem::exists(m_pool_directory / signature_filename)) {

            PLOGD << fmt::format("\n\t-> Adding the signature file '{}' to the download queue\n",
                pkg.filename() + ".sig");

            downloader.enqueue(signature_url);
        }

        if (std::filesystem::exists(m_pool_directory / pkg.filename())) {

            PLOGD << fmt::format("\n\t-> Package '{}' is already downloaded, skipping\n", pkg.name());

            continue;
        }

        PLOGD << fmt::format("\n\t-> Adding the file '{}' to the download queue\n", pkg.filename());

        downloader.enqueue(package_url);
    }

    if (downloader.download_queue_size() > 0) {

        PLOGD << fmt::format("\n\t-> We start downloading {} files\n", std::to_string(downloader.download_queue_size()));

        result = downloader.download();

        PLOGD << fmt::format("\n\t-> {} files downloaded successfully\n", std::to_string(result.size()));

        for (const auto& iter : result) {

            if (iter.extension() != ".sig") {
                package pkg(iter.filename());

                PLOGD << fmt::format("\n\t-> We put the '{}' package in the '{}/{}/{}' section\n",
                    pkg.name(), m_branch_name, m_repository->name(), section->name());

                section->emplace_package(pkg);
            }
        }
    }

    return result;
}

void synchronize::make_symlinks(const std::set<std::filesystem::path>& target_files, const std::filesystem::path& target_directory)
{
    if (!std::filesystem::exists(target_directory))
        std::filesystem::create_directories(target_directory);

    for (const auto& file : target_files) {

        if (std::filesystem::exists(file)) {

            auto filename = file.filename();
            auto symlink_path = target_directory / filename;

            if (std::filesystem::is_symlink(symlink_path)) {

                PLOGD << fmt::format("\n\t-> Symlink to '{}' in '{}' already exists\n", filename.string(),
                    target_directory.string());

                continue;
            }

            PLOGD << fmt::format("\n\t-> Making symlink at {}/{}\n", target_directory.string(),
                filename.string());

            std::filesystem::create_symlink(std::filesystem::relative(file, target_directory), symlink_path);
        }
    }
}

void synchronize::generate_database(const models::rsection* section)
{
    auto repository_name = m_repository->name();
    auto section_directory = section->directory();
    auto database_path = section_directory / (repository_name + ".db.tar.xz");

    std::vector<std::string> files;

    files.push_back(database_path);

    for (const auto& pkg : section->packages()) {
        files.push_back(section_directory / pkg.filename());
    }

    PLOGI << section->packages().size();

    repository_script("repo-add", files);
}

}
