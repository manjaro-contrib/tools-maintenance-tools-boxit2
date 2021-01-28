#include "global.h"
#include <services/user_management.h>
#include <services/package_management.h>
#include <services/authorizer.h>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <fstream>
#include <boost/process.hpp>
#include <utils.h>
#include <unistd.h>
#include <fmt/printf.h>
#include <grpc++/grpc++.h>
static std::shared_ptr<grpc::Channel> channel;

std::map< std::string, std::function< void(const std::vector<std::string>& params) > > commands {
    {"useradd", [](const std::vector<std::string>& parameters){user_management(channel).add_user(parameters[1], utils::sha256(parameters[2]));}},
    {"userdel", [](const std::vector<std::string>& parameters){user_management(channel).remove_user(parameters[1]);}},
    {"sync", []([[maybe_unused]] const std::vector<std::string>& parameters){
            bool result = package_management(channel).sync(parameters.size()>1?parameters[1]:"");
            if(result){
            std::cout<<"Successfully started synchronization\n";
            }
        }},
    {"snap", []([[maybe_unused]] const std::vector<std::string>& parameters){
            bool result = package_management(channel).snap(parameters[1], parameters[2]);
            if(result){
                std::cout<<"Successfully started snapshot from " << parameters[1] << " to " << parameters[2] << "\n";
            }
        }},
    {"mount", [](const std::vector<std::string>& parameters){
            namespace bp = boost::process;
            boost::process::spawn("./boxit-fuse-app", parameters[1], bp::std_out > bp::null );
        }},
    {"compare", [](const std::vector<std::string>& parameters){
            auto comparison = package_management(channel).compare(parameters[1], parameters[2]);
            std::cout <<fmt::format("┌{0:─^30}┬{0:─^30}┬{0:─^30}┐\n","");
            std::cout <<fmt::format("│{:^30}│{:^30}│{:^30}│\n", "Package",parameters[1], parameters[2]);
            std::cout <<fmt::format("├{0:─^30}┼{0:─^30}┼{0:─^30}┤\n","");

            for(const auto& [name, evrs] : comparison){
                auto first_evr = evrs.first;
                auto second_evr = evrs.second;
                if(first_evr.string()!=second_evr.string()){
                    std::cout << fmt::format("│{:^30}│{:^30}│{:^30}│\n", name, first_evr.string(), second_evr.string());
                }
            }

            std::cout <<fmt::format("└{0:─^30}┴{0:─^30}┴{0:─^30}┘\n","");
        }}


};



int main(int argc, char** argv){
    std::vector<std::string> args(argv+1, argv+argc);

    if(args.empty()){
        utils::draw_logo();
        std::cout<<"Usage: "<<argv[0]<<" OPERATION\n";
        return 0;
    }

    if(!global::settings.get<std::string>("host").has_value()){
        std::string hostname;
        std::cout<< "Host: ";
        std::cin >> hostname;

        std::size_t colonIndex;
        if((colonIndex = hostname.find(":"))!=std::string::npos){

            global::settings.set("host", hostname.substr(0,colonIndex-1));
            global::settings.set("port", hostname.substr(colonIndex+1, hostname.size()-colonIndex));

        } else {

            global::settings.set("host", std::string(hostname));
        }
        global::settings.save();

    }
    if(!global::settings.get<std::string>("port").has_value()){
        std::string port;
        std::cout<< "Port: ";
        std::cin >> port;

        global::settings.set("port", std::string(port));

        global::settings.save();
    }



    auto host = global::settings.get<std::string>("host").value_or("localhost");
    auto port = global::settings.get<std::string>("port").value_or(std::to_string(global::defaultPort));
    channel = grpc::CreateChannel(host+":"+port,
                          grpc::InsecureChannelCredentials());
    
    //check for version
//     auto version = service_base::get_version();
//     if(version.empty()){
//         return 0;
//     }
// 
//     if(!global::settings["username"].IsDefined()){
//         std::string username;
// 
//         std::cout<<"Username: ";
//         std::cin>>username;
// 
//         global::settings["username"] = username;
// 
//     }
//     
//        if(version==BOXIT_VERSION){
//     } else {
//         std::cout << "Version mismatch" << version << "(server) vs " << BOXIT_VERSION << "(client)!\nPlease update your cli tool\n";
//     }
    
       if(argc>1){
            commands.at(argv[1])(args);
        }


 

}
