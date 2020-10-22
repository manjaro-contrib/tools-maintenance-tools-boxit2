#pragma once
#include <yaml-cpp/yaml.h>
namespace Global {
 inline YAML::Node settings = YAML::LoadFile("config.yml");
 const int defaultPort = 5000;

}
