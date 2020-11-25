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
#include <utils/secret.h>

std::ofstream fout("config.yml");

std::map< std::string, std::function< void(const std::vector<std::string>& params) > > commands {
    {"useradd", [](const std::vector<std::string>& parameters){user_management::add_user(parameters[1], utils::sha256(parameters[2]));}},
    {"sync", []([[maybe_unused]] const std::vector<std::string>& parameters){
            bool result = package_management::sync(parameters.size()>1?parameters[1]:"");
            if(result){
            std::cout<<"Successfully started synchronization\n";
            }
        }},
    {"snap", []([[maybe_unused]] const std::vector<std::string>& parameters){
            bool result = package_management::snap(parameters[1], parameters[2]);
            if(result){
                std::cout<<"Successfully started snapshot from " << parameters[1] << " to " << parameters[2] << "\n";
            }
        }},
    {"mount", [](const std::vector<std::string>& parameters){
            namespace bp = boost::process;
            boost::process::spawn("./boxit-fuse-app", parameters[1], bp::std_out > bp::null );
        }},

};



int main(int argc, char** argv){
    std::vector<std::string> args(argv+1, argv+argc);

    if(args.empty()){
        utils::draw_logo();
        std::cout<<"Usage: "<<argv[0]<<" OPERATION\n";
        return 0;
    }

    if(!Global::settings["host"].IsDefined()){
        std::string hostname;
        std::cout<< "Host: ";
        std::cin >> hostname;

        std::size_t colonIndex;
        if((colonIndex = hostname.find(":"))!=std::string::npos){

            Global::settings["host"] = hostname.substr(0,colonIndex-1);
            Global::settings["port"] = hostname.substr(colonIndex+1, hostname.size()-colonIndex);

        } else {

            Global::settings["host"] = hostname;



        }
    }

    if(!Global::settings["port"].IsDefined()){
        std::string port;
        std::cout<< "Port: ";
        std::cin >> port;

        Global::settings["port"] = port;
    }

    //check for version
    auto version = service_base::get_version();
    if(version.empty()){
        return 0;
    }

    if(!Global::settings["username"].IsDefined()){
        std::string username;

        std::cout<<"Username: ";
        std::cin>>username;

        Global::settings["username"] = username;

    }

    fout<<Global::settings;
    fout.flush();
    std::string password;
    secret sct = secret::lookup(Global::settings["username"].as<std::string>());
    if(sct.m_name.empty()){
        std::string password = getpass((Global::settings["username"].as<std::string>()+" password: ").c_str());
        sct.m_name = Global::settings["username"].as<std::string>();
        sct.m_password = password;
        if(!sct.store()){
            std::cout<<"Can't store secret in a keychain\n";
        }
    } else {
        password = sct.m_password;
    }


    auto hashed = utils::sha256(password);

    if(authorizer::authorize(Global::settings["username"].as<std::string>(),hashed).empty()){
        std::cout<<"Username or password is incorrect\n";
        return 0;
    }



    if(version==BOXIT_VERSION){

        if(argc>1){
            commands.at(argv[1])(args);
        }

    } else {
        std::cout << "Version mismatch" << version << "(server) vs " << BOXIT_VERSION << "(client)!\nPlease update your cli tool\n";
    }

}
