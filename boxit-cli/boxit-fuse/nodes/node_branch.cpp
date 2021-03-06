#include "node_branch.h"
#include <fs_accessor.h>


std::set< std::string > node_branch::readdir()
{
     return fs_accessor(m_channel).get_branch(m_name);
}
