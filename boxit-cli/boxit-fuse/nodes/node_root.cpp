#include "node_root.h"
#include <fs_accessor.h>


std::set< std::string > node_root::readdir()
{
        return fs_accessor(m_channel).get_root();
}
