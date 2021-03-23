#include "node_package.h"
#include <fs_accessor.h>
std::optional<struct stat> node_package::getattr()
{
        return node_base_file::getattr();
}

std::any node_package::read()
{
    //TODO
}

void node_package::write(std::istream& data, off_t offset)
{
    fs_accessor(m_channel).write_overlay(m_pkg.filename(), offset, data);
}

bool node_package::unlink()
{
    return fs_accessor(m_channel).remove(m_branch, m_repo, m_pkg);
}

bool node_package::release()
{
    return fs_accessor(m_channel).register_package(m_branch, m_repo, m_pkg);
}

// int node_package::access(int mode)
// {
//     if(!fs_accessor(m_channel).exists(m_branch, m_repo, m_pkg.filename())){
//         return -1;
//     }
//     return 0;
// }
