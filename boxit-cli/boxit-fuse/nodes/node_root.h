#pragma once
#include "node_base.h"

class node_root : public node_base_folder
{
public:
    node_root() = default;
    virtual ~node_root() = default;
    virtual std::set< std::string > readdir() override;

};
