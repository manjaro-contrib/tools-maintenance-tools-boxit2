#pragma once
#include <fuse3/fuse.h>

#include <unistd.h>
#include <sys/stat.h>
#include <sys/vfs.h>
#include <grpc++/grpc++.h>

#include <string>
#include <filesystem>
#include <any>

#include <nodes/node_base.h>

class boxitfs
{
public:
    int getattr(const std::filesystem::path& path, struct stat& st);
    int readdir(const std::filesystem::path& path, std::any buffer, fuse_fill_dir_t filler, off_t offset);
    int write(const std::filesystem::path& path, std::any buffer, size_t size, off_t offset);
    int unlink(const std::filesystem::path& path);
    int release(const std::filesystem::path& path);
    int statfs(const std::filesystem::path& path, struct statvfs& sfs);
    int access(const std::filesystem::path& path, int mode);
    

    void set_сhannel(const std::shared_ptr<grpc::Channel> &channel);

private:
    std::unique_ptr<node_base> get_node(const std::filesystem::path& path);
    std::shared_ptr<grpc::Channel> m_channel;
};
