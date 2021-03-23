#include "boxitfs_fuse_operations.h"
#include "boxitfs.h"
namespace boxitfs_operations {
int readdir(const char *path, void * buffer, fuse_fill_dir_t filler, off_t offset, [[maybe_unused]] fuse_file_info *fi, [[maybe_unused]] fuse_readdir_flags flags)
{
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->readdir(path, buffer, filler, offset);
}

int getattr(const char * path,struct stat * stat, [[maybe_unused]] fuse_file_info *fi)
{
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->getattr(path, *stat);
}

int open(const char* path, fuse_file_info *fi)
{
    fi->direct_io = true;
    return 0;
}

int create(const char *path, mode_t mode, struct fuse_file_info *fi)
{
    fi->direct_io = true;
    auto result = reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->write(path, "", 0, 0);
    auto result1 = reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->release(path);
    return (result!=0 || result1!=0)?-1:0;
}

int write(const char* path, const char* buffer, size_t size, off_t offset, fuse_file_info *fi)
{
    fi->fh=1;
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->write(path, buffer, size, offset);
}
int unlink (const char *path)
{
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->unlink(path);
}

int release(const char *path, struct fuse_file_info *fi)
{
    if(fi->fh!=1){
        return 0;
    }
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->release(path);
} 

int statfs(const char* path, struct statvfs* sfs)
{
    return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->statfs(path,*sfs);
}
int access(const char* path, int type)
{
        return reinterpret_cast<boxitfs*>(fuse_get_context()->private_data)->access(path,type);
}
}

boxitfs_fuse_operations::boxitfs_fuse_operations()
{
    fuse_operations::readdir = &boxitfs_operations::readdir;
    fuse_operations::getattr = &boxitfs_operations::getattr;
    fuse_operations::write = &boxitfs_operations::write;
    fuse_operations::unlink = &boxitfs_operations::unlink;
    fuse_operations::release = &boxitfs_operations::release;
    fuse_operations::open = &boxitfs_operations::open;
    fuse_operations::create = &boxitfs_operations::create;
    fuse_operations::statfs = &boxitfs_operations::statfs;
    fuse_operations::access = &boxitfs_operations::access;
}
