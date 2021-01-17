#include "boxitfs.h"

int boxitfs::getattr(const std::filesystem::path &path, struct stat &st)
{
    auto node = m_tree.get_node(path);

    if(node){
        st = node->getattr();

        return 0;
    } else {
        return -1;
    }
}

int boxitfs::readdir(const std::filesystem::path &path, std::any buffer, fuse_fill_dir_t filler, off_t offset)
{
    auto node = m_tree.get_node(path);
    if(node){
        auto dirs = node->readdir();



        for (const auto& dir : dirs)
        {
            printf("dir: %s\n", dir.c_str());
            filler(std::any_cast<void*>(buffer), dir.c_str(), NULL, 0, fuse_fill_dir_flags());
        }
        return 0;
    } else {
        return 1;
    }
}
