#include "node.h"

std::string node::name() const
{
    return m_name;
}

void node::set_name(const std::string &name)
{
    m_name = name;
}
