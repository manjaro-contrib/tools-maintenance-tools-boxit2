#include "settings_manager.h"

settings_manager::settings_manager(const std::filesystem::__cxx11::path &path)
    :m_settings_node(YAML::LoadFile(path))
{

}
