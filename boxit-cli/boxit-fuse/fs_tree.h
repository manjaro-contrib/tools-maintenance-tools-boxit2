#pragma once
#include <memory>
#include "node_data.h"
#include "node.h"
#include <filesystem>
class fs_tree
{
public:
    fs_tree() = default;
    std::unique_ptr<node_data> get_node(const std::filesystem::path& path);
};
