#pragma once

#include "commands/command.h"
#include "models/rsection.h"
#include "package.h"
#include <filesystem>
#include <plog/Log.h>
#include <string>

namespace bxt::commands {

class synchronize : public command {
public:
    synchronize(options& parameters);

    virtual ~synchronize() = default;

    virtual void execute() override;

private:
    std::set<package> fetch_available_packages(const std::string& url, const std::string& section_name);
    std::set<std::filesystem::path> download_packages(const std::set<package>& packages, models::rsection* section);
    void make_symlinks(const std::set<std::filesystem::path>& target_files, const std::filesystem::path& target_directory);
    void generate_database(const models::rsection* section);
};

}
