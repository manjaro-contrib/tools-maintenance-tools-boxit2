#pragma once
#include <memory>
#include <vector>

template <class TData>
class node
{
public:
    node();

private:
    std::vector<std::unique_ptr<node>> m_nd;
};
