#pragma once
#include "node_base.h"
#include <types.h>

class node_branch : public node_base_folder
{
public:
    explicit node_branch(const branch_t& branch_name):m_name(branch_name){}

    virtual std::set< std::string > readdir();
private:
    branch_t m_name;
};
