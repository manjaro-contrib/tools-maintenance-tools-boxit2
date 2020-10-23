#include "global.h"
#include "user_management.h"
#include "package_management.h"
#include <string>
#include <vector>
#include <map>
#include <functional>

std::map< std::string, std::function< void(const std::vector<std::string>& params) > > commands {
    {"useradd", [](const std::vector<std::string>& parameters){user_management::add_user(parameters[1], parameters[2]);}},
    {"sync", []([[maybe_unused]] const std::vector<std::string>& parameters){
            package_management::sync(parameters.size()>1?parameters[1]:"");
        }}
};

int main(int argc, char** argv){
    std::vector<std::string> args(argv+1, argv+argc);
    if(argc>1){
        commands.at(argv[1])(args);

    }
}
