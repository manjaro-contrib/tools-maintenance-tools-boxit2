#include "boxitfs_fuse_operations.h"
#include "boxitfs.h"

int readdir(const char *path, void * buffer, fuse_fill_dir_t filler, off_t offset, [[maybe_unused]] fuse_file_info *fi, [[maybe_unused]] fuse_readdir_flags flags)
{
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->readdir(path, buffer, filler, offset);
}

int getattr(const char * path,struct stat * stat, [[maybe_unused]] fuse_file_info *fi)
{
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->getattr(path, *stat);
}

int write(const char* path, const char* buffer, size_t size, off_t offset, fuse_file_info *fi)
{
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->write(path, buffer, size, offset);
}
int unlink (const char *path)
{
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->unlink(path);
}

int release(const char *path, struct fuse_file_info *fi)
{
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->release(path);
}    

boxitfs_fuse_operations::boxitfs_fuse_operations()
{
    fuse_operations::readdir = &::readdir;
    fuse_operations::getattr = &::getattr;
    fuse_operations::write = &::write;
    fuse_operations::unlink = &::unlink;
    fuse_operations::release = &::release;
}
