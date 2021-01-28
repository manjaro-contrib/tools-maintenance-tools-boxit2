#pragma once
#include <string>

struct evr{
    static evr parse(const std::string& evr_string);

    std::string epoch;
    std::string version;
    std::string release;

    std::string string() const;
    bool empty() const {return epoch.empty() && version.empty() && release.empty();}
};

class package
{

public:
    evr version() const;
    std::string filename() const {return m_file_name;}
    std::string name() const;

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
