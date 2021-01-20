#ifndef SETTINGS_MANAGER_H
#define SETTINGS_MANAGER_H
#include <yaml-cpp/yaml.h>
#include <filesystem>

class settings_manager
{
public:
    settings_manager(const std::filesystem::path& path);

    template<class T>
    std::optional<T> get(const std::string& key)
    {
        if(m_settings_node[key].IsDefined()){
            return m_settings_node[key].as<T>();
        }
        return std::optional<T>();
    }

    template<class T>
    bool set(const std::string& key, const T&& value){
        try{
            m_settings_node[key] = value;
            return true;
        }catch(...){
            return false;
        }
    }

    void reload();
    void save();



private:
    std::filesystem::path m_path;
    YAML::Node m_settings_node;
};

#endif // SETTINGS_MANAGER_H
