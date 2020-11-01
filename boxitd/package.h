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

    bool operator<(const package& other){
        return other.m_file_name < m_file_name;
    }

};
inline bool operator< (const package &left, const package &right){
    return left.m_file_name < right.m_file_name;
}
