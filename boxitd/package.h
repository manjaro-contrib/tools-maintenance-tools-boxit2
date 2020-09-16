#pragma once
#include <string>

struct evr{
    static evr parse(const std::string& evr_string);

    std::string epoch;
    std::string version;
    std::string release;


};

struct package
{

    evr version();

    std::string m_file_name;
};
