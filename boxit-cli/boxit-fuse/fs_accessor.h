#pragma once
#include <services/service_base.h>
#include <types.h>

class fs_accessor : public service_base
{
public:
    fs_accessor();

    static std::vector<branch_t> get_branches();
    static std::vector<repo_t> get_repos(const branch_t& branch);
};
