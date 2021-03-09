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


inline std::string load_cert(const std::string& key_cert_file){
    auto path = global::settings.get<std::string>("certs_path").value_or("certs") + "/" + key_cert_file;
        if(!std::filesystem::exists(path)){
            return "";
        }

    std::ifstream cert_file(path);

    return {std::istreambuf_iterator<char>(cert_file), std::istreambuf_iterator<char>()};

}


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
            if(comparison.empty()){
                std::cout << "Repositories are equal\n";
            }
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

std::string prompt_to_config(const std::string& key, const std::string& description, bool allow_empty = false){
    auto value = global::settings.get<std::string>(key);
    if(!value){
        
        do {
            std::cout<< fmt::format("{}: ", description);
            std::cin >> *value;
        } while (!allow_empty && value == "");

        global::settings.set(key, std::string(*value));

        global::settings.save();
        
    }
    return *value;
}

void passwd(){
    auto username = global::settings.get<std::string>("username");
    if(username && secret::remove(*username)){
        std::cout << fmt::format("Successfully removed password for {}\n", *username);
    } else {
        prompt_to_config("username", "Username");
    }
    get_password();
}
        

int main(int argc, char** argv){
    std::vector<std::string> args(argv+1, argv+argc);

    if(args.empty() || args[0]=="help"){
        utils::draw_logo();
        
        std::cout<<fmt::format(
            "Usage: {} OPERATION\n\n"
            "OPERATION:\n\n"
            "   sync [repo] - syncrhonize database [for a specific repository]\n"
            "   compare [source] [target] - compare source branch and target branch\n"
            "   mount [folder] - mounts boxitfs as a local filesystem\n"
            "   snap [source] [target] - snapshot source branch to target branch\n"
            "   useradd [name] - add a new user\n"
            "   userdel [name] - delete an existing user\n\n",
            argv[0]
        );
        return 0;
    }
    if(args[0] == "passwd"){
        passwd();
        return 0;
    }
    if(!commands.contains(args[0])){
        std::cout<<"Invalid operation. Use help for a list of operations\n";
        return 0;
    }

    if(!global::settings.get<std::string>("host").has_value()){
        std::string hostname;
        do {
        std::cout<< "Host: ";
        std::cin >> hostname;
        } while (hostname.empty());

        std::size_t colonIndex;
        if((colonIndex = hostname.find(":"))!=std::string::npos){

            global::settings.set("host", hostname.substr(0,colonIndex-1));
            global::settings.set("port", hostname.substr(colonIndex+1, hostname.size()-colonIndex));

        } else {
            global::settings.set("host", std::string(hostname));
        }
        global::settings.save();

    }
    
    


    auto host = global::settings.get<std::string>("host").value_or("localhost");
    auto port = prompt_to_config("port", "Port");

    std::string cert = load_cert("server.crt");

    grpc::SslCredentialsOptions ssl_opts = {.pem_root_certs = cert};

    auto creds = grpc::SslCredentials(ssl_opts);
    grpc::ChannelArguments chargs;
    auto target_override = global::settings.get<std::string>("ssl-target");
    if(target_override.has_value()){
        chargs.SetSslTargetNameOverride(target_override.value());
    }
    

    channel = grpc::CreateCustomChannel(host+":"+port,
                          creds, chargs);
    
    if(channel->GetState(false)==grpc_connectivity_state::GRPC_CHANNEL_SHUTDOWN 
        || channel->GetState(false)==grpc_connectivity_state::GRPC_CHANNEL_TRANSIENT_FAILURE){
        std::cout<<fmt::format("Server {} connection failed", host+":"+port);
        return 0;
    }
    

     prompt_to_config("username", "Username");
     
     get_password();
    
     commands.at(argv[1])(args);
    
}
