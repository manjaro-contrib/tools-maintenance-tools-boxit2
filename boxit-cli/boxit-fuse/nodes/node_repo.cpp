#include "node_repo.h"
#include <fs_accessor.h>



std::set< std::string > node_repo::readdir()
{
    return fs_accessor(m_channel).get_repo_packages(m_branch,m_repo);
}

std::optional< struct stat > node_repo::getattr() 
{
    auto stats = node_base_folder::getattr();
    
    if(!stats){
        return {};
    }
    stats->st_mode += S_IWUSR + S_IWGRP;
    
    return stats;
}
