#pragma once
#include "node_base.h"

class node_signature : public node_base_file
{
public:
    virtual void write(std::istream& data, off_t offset);

    virtual bool unlink();

};
