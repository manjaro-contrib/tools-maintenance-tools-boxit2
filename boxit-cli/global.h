#pragma once
#include <settings_manager.h>
#include <string>
namespace global {
 inline settings_manager settings("config.yml");
 const int defaultPort = 5000;


}
