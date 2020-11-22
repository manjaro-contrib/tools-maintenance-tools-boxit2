#include "settings_manager.h"

settings_manager::settings_manager(const std::filesystem::path &path)
    :m_path(path),m_settings_node(YAML::LoadFile(path))
{

}

void settings_manager::reload()
{
    m_settings_node = YAML::LoadFile(m_path);
}
