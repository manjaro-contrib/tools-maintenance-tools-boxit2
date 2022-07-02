#pragma once

#include "models/rsection.h"
#include "package.h"
#include <commands/command.h>
#include <filesystem>

namespace bxt::commands {

struct remove_options : public options {
    std::set<package> remove_list;
};

class remove : public command {
public:
    remove(remove_options& parameters);
    virtual ~remove() = default;

    virtual void execute() override;

protected:
    std::shared_ptr<models::rsection> search_section(const std::string& section_name);
    void remove_file(const std::filesystem::path& filepath);

protected:
    std::set<package> m_remove_list;
    std::string m_section_name;
};

}
