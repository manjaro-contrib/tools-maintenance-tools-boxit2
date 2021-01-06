#pragma once
#include <memory>
#include "node_data.h"
#include "node.h"
#include <filesystem>
class fs_tree
{
public:
    fs_tree() = default;



    node_data get_node(const std::filesystem::path& path);



private:

    struct node
    {
        std::string m_name;
//        node_data m_data;

        std::vector<std::unique_ptr<node>> m_children;
    };


    std::unique_ptr<node> root;
};
