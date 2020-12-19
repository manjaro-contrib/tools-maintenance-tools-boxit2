#pragma once
#include <fuse3/fuse.h>

#include <unistd.h>
#include <sys/stat.h>

#include <string>
#include <filesystem>
#include <any>

#include "fs_tree.h"
class boxitfs
{
public:
    int getattr(const std::filesystem::path& path, struct stat& st);
    int readdir(const std::filesystem::path& path, std::any buffer, fuse_fill_dir_t filler, off_t offset);

private:
    fs_tree m_tree;
};
