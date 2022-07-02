#pragma once

#include "models/rsection.h"
#include <filesystem>
#include <memory>
#include <string>
#include <yaml-cpp/yaml.h>

namespace bxt::models {

class repository {
public:
    repository(const std::string& name, const std::filesystem::path& parent_directory);

    std::shared_ptr<rsection> root();
    const std::string& name() const;
    const std::filesystem::path& directory() const;

    void fetch_from_yaml(const YAML::Node& sections_node);

    virtual ~repository() = default;

private:
    std::string m_name;
    std::filesystem::path m_directory;
    std::shared_ptr<rsection> m_root;
};

}
