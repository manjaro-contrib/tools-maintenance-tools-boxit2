#pragma once
#include <yaml-cpp/yaml.h>
#include <string>
namespace global {
 inline YAML::Node settings = YAML::LoadFile("config.yml");
 const int defaultPort = 5000;


}
