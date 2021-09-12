#pragma once

#include <chrono>
#include <string>
#include <filesystem>
#include <yaml-cpp/yaml.h>

struct transaction {
    std::string pkgname;

    std::chrono::time_point<uint64_t> transaction_time;
    std::string sha256_sum;
    std::string repository;
    std::string branch;


    static transaction from_yaml(const std::filesystem::path& file){
        if(!std::filesystem::exists(file)){
            throw new std::ios_base::failure("Transaction file not found");
        }
        YAML::Node transaction_yaml;
        if(!(transaction_yaml = YAML::LoadFile(file)).IsMap()){
            throw new std::ios_base::failure("Transaction file is not valid");
        }
        transaction result;

        result.sha256_sum = transaction_yaml["sha256sum"].as<std::string>();
        result.repository = transaction_yaml["repository"].as<std::string>();
        result.branch = transaction_yaml["branch"].as<std::string>();

    }
};
