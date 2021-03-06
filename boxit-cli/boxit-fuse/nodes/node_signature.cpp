#include "node_signature.h"
#include <fs_accessor.h>
void node_signature::write(std::istream& data, off_t offset)
{
    fs_accessor(m_channel).write_overlay(m_name, offset, data);
}

bool node_signature::unlink()
{
    
}

bool node_signature::release()
{
    return fs_accessor(m_channel).register_package(m_branch,m_repo, package(m_name.substr(0, m_name.length()-4)));
}
