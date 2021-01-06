#include "boxitfs_fuse_operations.h"
#include "boxitfs.h"

int readdir(const char *path, void * buffer, fuse_fill_dir_t filler, off_t offset, fuse_file_info *fi, fuse_readdir_flags flags)
{
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->readdir(path, buffer, filler, offset);
}

int getattr(const char * name,struct stat * stat, fuse_file_info *fi)
{

}


boxitfs_fuse_operations::boxitfs_fuse_operations()
{
    fuse_operations::readdir = &::readdir;
    fuse_operations::getattr = &::getattr;
}
