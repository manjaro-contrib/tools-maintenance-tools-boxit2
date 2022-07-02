#pragma once

#include "models/repository.h"
#include <filesystem>
#include <memory>
#include <string>
#include <utils.h>

namespace bxt::commands {

struct options {
    std::shared_ptr<bxt::models::repository> repository;
    std::filesystem::path& pool_directory;
    std::string branch_name;
    std::string section_name;
};

class command {
public:
    command(options& parameters);

    virtual void execute() = 0;
    virtual ~command() = default;

protected:
    bool repository_script(const std::string& script_path, const std::vector<std::string>& filenames)
    {
        namespace bp = boost::process;

        auto script = utils::get_script(script_path);

        if (!script.has_value()) {
            return false;
        }

        auto child = bp::child(script.value().string(), bp::args(filenames));
        child.wait();

        return child.exit_code() == 0;
    }

protected:
    std::shared_ptr<models::repository> m_repository;
    std::filesystem::path m_pool_directory;
    std::string m_section_name;
    std::string m_branch_name;
};

}
