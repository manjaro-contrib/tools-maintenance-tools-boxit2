#pragma once
#include <memory>
#include "node.h"
class fs_tree
{
public:
    fs_tree();


private:
    std::unique_ptr<node<std::string>> root;
};
