
#define FUSE_USE_VERSION 30


#include <fuse3/fuse.h>
#include <unistd.h>
#include <sys/types.h>

#include <iostream>
#include <cstring>
#include <string>
#include <chrono>
#include <set>
#include <filesystem>

#include <services/package_management.h>

std::set<std::string> branches;
std::map<std::string,
std::map<std::string, std::vector<std::string>>> repos;

std::map<std::string,
std::map<std::string, std::vector<std::string>>> local;

std::map<std::string, std::vector<uint8_t>> buffers;

constexpr timespec to_timespec(
        std::chrono::time_point<std::chrono::system_clock, std::chrono::nanoseconds> tp)
{
    auto secs = std::chrono::time_point_cast<std::chrono::seconds>(tp);
    auto ns = std::chrono::time_point_cast<std::chrono::nanoseconds>(tp) -
            std::chrono::time_point_cast<std::chrono::nanoseconds>(secs);

    return timespec{secs.time_since_epoch().count(), ns.count()};
}

static int do_getattr( const char *path_p, struct  stat *st, struct fuse_file_info* fi )
{
    std::filesystem::path path(path_p);

    st->st_uid = getuid();
    st->st_gid = getgid();
    st->st_atim = to_timespec(std::chrono::system_clock::now());
    st->st_mtim = to_timespec(std::chrono::system_clock::now());
    std::vector<std::string> pathParts;
    for(const auto& fname : path){
        pathParts.emplace_back(fname);
    }

    if ( path == "/")
    {
        st->st_mode = S_IFDIR | 0755;
        st->st_nlink = 2;
    }
    else if ((pathParts.size()==2 && repos.contains(pathParts[1])) ||
             (pathParts.size()==3 && repos[pathParts[1]].contains(pathParts[2])))
    {
        st->st_mode = S_IFDIR | 0644;
        st->st_nlink = 1;
    } else {
        st->st_mode = S_IFREG | 0644;
        st->st_nlink = 1;
    }

    return 0;
}

static int do_readdir( const char *path_p, void *buffer, fuse_fill_dir_t filler, off_t offset, struct fuse_file_info *fi, enum fuse_readdir_flags )
{
    std::filesystem::path path(path_p);
    filler( buffer, ".", nullptr, 0, fuse_fill_dir_flags() );
    filler( buffer, "..", nullptr, 0, fuse_fill_dir_flags() );

    if ( path == "/" )
    {
        for(auto& branch : branches ){
            filler( buffer, branch.c_str(), nullptr, 0, fuse_fill_dir_flags() );
        }

    } else if (branches.contains(path.filename())){

        for(auto& [reponame, repo_pkgs]:repos[path.filename()]){
            filler( buffer, reponame.c_str(), nullptr, 0, fuse_fill_dir_flags() );
        }

    } else
    {
        std::vector<std::string> pathParts;
        for(const auto& fname : path){
            pathParts.emplace_back(fname);
        }

        if (repos.contains(pathParts[1]) && repos.at(pathParts[1]).contains(pathParts[2])) {
            for(auto& pkg : repos.at(pathParts[1]).at(pathParts[2])){
                struct stat st;
                st.st_mode = S_IFREG | 0644;
                filler( buffer, pkg.c_str(), &st, 0, fuse_fill_dir_flags() );
            }

        }
        if (local.contains(pathParts[1]) && local.at(pathParts[1]).contains(pathParts[2])) {

            for(auto& pkg : local.at(pathParts[1]).at(pathParts[2])){
                struct stat st;
                st.st_mode = S_IFREG | 0644;
                filler( buffer, pkg.c_str(), &st, 0, fuse_fill_dir_flags() );
            }
        }
    }

    return 0;
}

static int do_read( const char *path_p, char *buffer, size_t size, off_t offset, struct fuse_file_info *fi )
{
    std::string path (path_p);

    return -1;



    //    memcpy( buffer, selectedText + offset, size );

    //    return strlen( selectedText ) - offset;
}
static int do_create(const char *path_p, mode_t, struct fuse_file_info *){
    std::filesystem::path path (path_p);

    std::vector<std::string> pathParts;
    for(const auto& fname : path){
        pathParts.emplace_back(fname);
    }

    local[pathParts[1]][pathParts[2]].emplace_back(pathParts[3]);
    return 0;
}

static int do_write(const char *path_p, const char *src, size_t s, off_t off,
                    struct fuse_file_info *)
{

    std::filesystem::path path(path_p);

    auto data = reinterpret_cast<const uint8_t*>(src);

    std::vector<std::string> pathParts;
    for(const auto& fname : path){
        pathParts.emplace_back(fname);
    }

    local[pathParts[1]][pathParts[2]].emplace_back(pathParts[3]);

    buffers[path] = std::vector<uint8_t>(data,data+s);

    return s;

}

int do_statfs (const char *, struct statvfs *stats){
    stats->f_bsize = 1;
    stats->f_bavail = 10240000000;
    stats->f_blocks=10240000000;



    return 0;
}

static struct fuse_operations operations = {
    .getattr	= do_getattr,
    .read		= do_read,
    .write      = do_write,
    .statfs     = do_statfs,
    .readdir	= do_readdir,
    .create     = do_create,


};

int main( int argc, char *argv[] )
{
    branches = package_management::pull_branches();
    for(const auto& br : branches){

        auto pulled = package_management::pull(br);

        repos.emplace(br,pulled);
    }

    return fuse_main( argc, argv, &operations, nullptr );
}
