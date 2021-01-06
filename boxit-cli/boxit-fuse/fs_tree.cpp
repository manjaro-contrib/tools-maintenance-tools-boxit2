#include "fs_tree.h"

node_data fs_tree::get_node(const std::filesystem::path &path)
{
   std::vector<std::string> path_parts;
    for(auto& part : path){
        path_parts.emplace_back(part);
    }


    switch (path_parts.size()) {
    case 0:

        break;
    case 1:

        break;
    case 2:

        break;
    }

}
