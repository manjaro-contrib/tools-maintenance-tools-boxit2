#pragma once
#include <openssl/sha.h>
#include <sstream>
#include <string>
#include <iomanip>
#include <iostream>
#include <grpc++/grpc++.h>
namespace utils {

inline std::string extract_metadata(::grpc::ServerContext* ctx,const std::string& key)
{
    auto it = ctx->auth_context()->FindPropertyValues(key)[0];
    return {it.begin(), it.end()};
}

 inline std::string sha256(const std::string& str)
{
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, str.c_str(), str.size());
    SHA256_Final(hash, &sha256);
    std::stringstream ss;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++)
    {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }
    return ss.str();
}
 inline std::string box =
         "                                               \n"
         " ______                    _____  _     _____  \n"
         "|_   _ \\                  |_   _|/ |_  / ___ `.\n"
         "  | |_) |   .--.   _   __   | | `| |-'|_/___) |\n"
         "  |  __'. / .'`\\ \\[ \\ [  ]  | |  | |   .'____.'\n"
         " _| |__) || \\__. | > '  <  _| |_ | |, / /_____ \n"
         "|_______/  '.__.' [__]`\\_]|_____|\\__/ |_______|\n"
         "                                               \n"
        "\n";

 inline void draw_logo() {
    std::cout<<box;
}
}
