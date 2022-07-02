#pragma once

#include "Url.h"
#include "package.h"
#include <filesystem>
#include <fmt/color.h>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace bxt::exceptions::repository {

class package_not_found : public std::exception {

public:
    package_not_found(const std::string& section_name, const std::string& package_name)
        : m_message(fmt::format("No such package '{}' in section '{}'", package_name, section_name))
    {
    }

public:
    virtual const char* what() const noexcept override
    {
        return m_message.c_str();
    }

private:
    std::string m_message;
};

}

namespace bxt::models {

class rsection {

    struct rsection_cmp {
        bool operator()(std::shared_ptr<rsection> x, std::shared_ptr<rsection> y) const
        {
            return x->name() != y->name();
        }
    };

public:
    rsection(const std::string& name, const std::string& url,
        const std::filesystem::path& parent_directory);

    const std::string& name() const;
    const std::filesystem::path& directory() const;
    const homer6::Url url() const;
    const std::set<std::string>& ignores() const;
    const std::set<package>& packages() const;

    std::set<std::shared_ptr<rsection>, rsection_cmp> childs();

    std::shared_ptr<rsection> emplace_section(const std::string& name, const std::string& url,
        const std::filesystem::path& parent_directory);

    void emplace_package(const std::string& filename);
    void emplace_package(const package& pkg);
    void emplace_ignores(const std::vector<std::string>& ignores);
    void remove_package(const package& object);

    virtual ~rsection() = default;

private:
    std::string m_name;
    std::filesystem::path m_directory;
    std::string m_url;
    std::mutex m_rsection_mutex;
    std::set<std::shared_ptr<rsection>, rsection_cmp> m_sections;
    std::set<std::string> m_ignores;
    std::set<package> m_packages;
};

}
