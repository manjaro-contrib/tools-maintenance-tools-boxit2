#pragma once
#include <yaml-cpp/yaml.h>
#include <string>
namespace Global {
 inline YAML::Node settings = YAML::LoadFile("config.yml");
 const int defaultPort = 5000;

 std::string read_line(const std::string& message);

}
