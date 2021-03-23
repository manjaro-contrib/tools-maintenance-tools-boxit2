#pragma once
#include <grpc++/grpc++.h>
#include <any>
#include <optional>
#include <set>
#include <istream>
#include <sys/stat.h>
#include <unistd.h>
class node_base
{
public:
    virtual ~node_base() = default;
    virtual std::optional<struct stat> getattr() {
        struct stat result;
   
        result.st_uid = getuid();
        result.st_gid = getgid();

        result.st_mode = S_IRUSR + S_IRGRP + S_IXUSR;
        
        return result;
    };
    virtual std::any read(){return {};}
    virtual std::set<std::string> readdir(){return {};};
    virtual void write(std::istream& data, off_t offset){}
    virtual bool unlink(){return false;}
    virtual bool release(){return false;}
    virtual int access(int type){return 0;}

    void set_channel(std::shared_ptr<grpc::Channel> channel){
        m_channel = channel;
    }
    
protected:
    std::shared_ptr<grpc::Channel> m_channel;
};

class node_base_folder : public node_base 
{
public:
    virtual ~node_base_folder() = default;
    virtual std::optional<struct stat> getattr() override{
        auto result = node_base::getattr();
        if(!result){return{};}
        
        result->st_mode += S_IFDIR;

        return result;
    }  
protected:
    node_base_folder():node_base(){}
};

class node_base_file : public node_base
{
public:
    virtual ~node_base_file() = default;

     virtual std::optional<struct stat> getattr() override{
        auto result = node_base::getattr();
        if(!result){return{};}
        
        result->st_size = 0;
        
        result->st_mode += S_IFREG;

        return result;
    }  
};
