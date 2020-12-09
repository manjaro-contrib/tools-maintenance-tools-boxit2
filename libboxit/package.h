#pragma once
#include <string>

struct evr{
    static evr parse(const std::string& evr_string);

    std::string epoch;
    std::string version;
    std::string release;


};

class package
{

public:
    evr version();
    std::string filename() const {return m_file_name;};

    package(const std::string& fname):m_file_name(fname){}

    static int compare(const std::string& lh, const std::string& rh);

    bool operator<(const package& other)const{
        return compare(this->m_file_name, other.m_file_name)==-1;
    }

    bool operator>(const package& other)const{
        return compare(this->m_file_name, other.m_file_name)==1;
    }

    bool operator==(const package& other)const{
        return compare(this->m_file_name, other.m_file_name)==0;
    }

    bool operator<=(const package& other)const{
        auto ret = compare(this->m_file_name, other.m_file_name);

        return ret==-1 || ret==0;
    }
    bool operator>=(const package& other)const {
        auto ret = compare(this->m_file_name, other.m_file_name);

        return ret==1 || ret==0;
    }

private:
    std::string m_file_name;


};
inline bool operator<(const package& lh, const package& rh){
    return package::compare(lh.filename(),rh.filename())==-1;
}

