#include "rsection.h"

namespace bxt::models {

rsection::rsection(const std::string& name, const std::string& url,
    const std::filesystem::path& parent_directory)
    : m_name(name)
    , m_directory((parent_directory / m_name))
    , m_url(url)
    , m_rsection_mutex()
{
}

const std::string& rsection::name() const
{
    return m_name;
}

const std::filesystem::path& rsection::directory() const
{
    return m_directory;
}

const homer6::Url rsection::url() const
{
    return homer6::Url(m_url);
}

const std::set<std::string>& rsection::ignores() const
{
    return m_ignores;
}

const std::set<package>& rsection::packages() const
{
    return m_packages;
}

std::set<std::shared_ptr<rsection>, rsection::rsection_cmp> rsection::childs()
{
    return m_sections;
}

std::shared_ptr<rsection> rsection::emplace_section(const std::string& name, const std::string& url,
    const std::filesystem::path& parent_directory)
{
    std::scoped_lock<std::mutex> _guard(m_rsection_mutex);

    auto new_section = std::make_shared<rsection>(name, url, parent_directory);

    m_sections.emplace(new_section);

    return new_section;
}

void rsection::emplace_package(const std::string& filename)
{
    std::scoped_lock<std::mutex> _guard(m_rsection_mutex);

    m_packages.emplace(package(filename));
}

void rsection::emplace_package(const package& pkg)
{
    emplace_package(pkg.filename());
}

void rsection::emplace_ignores(const std::vector<std::string>& ignores)
{
    std::scoped_lock<std::mutex> _guard(m_rsection_mutex);

    m_ignores.insert(ignores.begin(), ignores.end());
}

void rsection::remove_package(const package& object)
{
    std::scoped_lock<std::mutex> _guard(m_rsection_mutex);

    if (!m_packages.contains(object))
        throw bxt::exceptions::repository::package_not_found(m_name, object.name());

    m_packages.erase(object);
}

}
