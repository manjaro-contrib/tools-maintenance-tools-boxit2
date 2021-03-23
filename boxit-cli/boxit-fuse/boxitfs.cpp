#include "boxitfs.h"
#include <iostream>

#include <nodes/node_root.h>
#include <nodes/node_branch.h>
#include <nodes/node_repo.h>
#include <nodes/node_package.h>
#include <nodes/node_signature.h>

int boxitfs::getattr(const std::filesystem::path &path, struct stat &st)
{
    auto node = get_node(path);

    if(node){
        auto st_opt = node->getattr();
        if(st_opt){
            st = *st_opt;
            return 0;
        } else {
            return -ENOENT;
        }
    } 
    
    return -ENOENT;
    
}

int boxitfs::readdir(const std::filesystem::path &path, std::any buffer, fuse_fill_dir_t filler, off_t offset)
{
    auto node = get_node(path);
    if(node){
        auto dirs = node->readdir();
        for (const auto& dir : dirs)
        {
            filler(std::any_cast<void*>(buffer), dir.c_str(), nullptr, 0, fuse_fill_dir_flags());
        }
        return 0;
    } else {
        return -1;
    }
}

int boxitfs::write(const std::filesystem::path &path, std::any buffer, size_t size, off_t offset)
{
    std::stringstream str;

    str.write(std::any_cast<const char*>(buffer), size);

    auto node = get_node(path);

    if(!node){
        return -1;
    }
    node->write(str, offset);


    return size;
}

int boxitfs::unlink(const std::filesystem::path &path)
{
    auto node = get_node(path);

    if(!node){
        return -1;
    }
    return node->unlink()?0:-1;
}
int boxitfs::release(const std::filesystem::path& path) 
{
    auto node = get_node(path);
    
    if(!node){
        return -1;
    }
    return node->release()?0:-1;
}

int boxitfs::access(const std::filesystem::path& path, int type)
{
    auto node = get_node(path);

    if(!node){return -ENOENT;}

    return node->access(type);
}


std::unique_ptr<node_base> boxitfs::get_node(const std::filesystem::path &path)
{
    std::vector<std::string> path_parts;
     for(auto& part : path){
         path_parts.emplace_back(part);
     }

     std::unique_ptr<node_base> node;


     switch (path_parts.size()) {
     case 1:
         node = std::make_unique<node_root>(node_root());
         break;
     case 2:
         node = std::make_unique<node_branch>(node_branch(path_parts[1]));
         break;
     case 3:
         node = std::make_unique<node_repo>(node_repo(path_parts[1],path_parts[2]));
         break;
    case 4:
        if(path_parts[3].ends_with(".pkg.tar.zst") 
            || path_parts[3].ends_with(".pkg.tar.xz")){
            node = std::make_unique<node_package>(node_package(path_parts[1],path_parts[2],path_parts[3]));
        } else if (path_parts[3].ends_with(".pkg.tar.zst.sig")
            || path_parts[3].ends_with(".pkg.tar.xz.sig")){
            node = std::make_unique<node_signature>(node_signature(path_parts[1],path_parts[2],path_parts[3]));
        } else {
            return nullptr;
        }
        break;
     default:
         return nullptr;
     }
     node->set_channel(m_channel);



     return node;

}

int boxitfs::statfs(const std::filesystem::path& path,struct statvfs& sfs) 
{
    sfs.f_namemax = 255;
    sfs.f_frsize = sfs.f_bsize = 1024;
    sfs.f_bavail = sfs.f_bfree = sfs.f_blocks 
        = 1000ULL * 1024 * 1024 * 1024 / sfs.f_frsize;
    sfs.f_favail = 1000;
    sfs.f_files = sfs.f_ffree = 1000000000;
    
    return 0;
}

void boxitfs::set_сhannel(const std::shared_ptr<grpc::Channel> &channel)
{
    m_channel = channel;
}


