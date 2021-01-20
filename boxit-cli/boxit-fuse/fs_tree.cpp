#include "fs_tree.h"

std::unique_ptr<node_data> fs_tree::get_node(const std::filesystem::path &path)
{
   std::vector<std::string> path_parts;
    for(auto& part : path){
        path_parts.emplace_back(part);
    }


    switch (path_parts.size()) {
    case 1:
        return std::make_unique<node_data_root>(node_data_root());
    case 2:
        return std::make_unique<node_data_branch>(node_data_branch(path_parts[1]));
    case 3:
        return std::make_unique<node_data_repo>(node_data_repo(path_parts[1],path_parts[2]));
    }

    return nullptr;

}
