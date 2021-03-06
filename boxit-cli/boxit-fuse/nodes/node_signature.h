#pragma once
#include "node_base.h"
#include <string>
#include <types.h>
class node_signature : public node_base_file
{
public:
    virtual void write(std::istream& data, off_t offset) override;

    virtual bool unlink() override;
    
    virtual bool release() override;
private:
    branch_t m_branch;
    repo_t m_repo;
    std::string m_name;
};
