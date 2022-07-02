#include "repository.h"
#include <filesystem>

namespace bxt::models {

repository::repository(const std::string& name, const std::filesystem::path& parent_directory)
    : m_name(name)
    , m_directory((parent_directory / name))
    , m_root(std::make_shared<rsection>("", "", m_directory))
{
}

std::shared_ptr<rsection> repository::root()
{
    return m_root;
}

const std::string& repository::name() const
{
    return m_name;
}

const std::filesystem::path& repository::directory() const
{
    return m_directory;
}

void repository::fetch_from_yaml(const YAML::Node& sections_node)
{
    auto root_ptr = m_root.get();

    for (const auto iter : sections_node) {
        auto name = iter["name"].as<std::string>();
        auto url = iter["url"].as<std::string>();

        auto section = root_ptr->emplace_section(name, url, m_directory);
        auto section_directory = section->directory();

        if (YAML::Node ignores = iter["ignores"]) {
            section.get()->emplace_ignores(ignores.as<std::vector<std::string>>());
        }
    }
}

}
