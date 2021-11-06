#pragma once
#include "access_command_base.h"

namespace db_access::commands {

class add : public base {
public:
    template<typename TContainer>
    add(const options<TContainer>&opts):base(opts){}

    virtual void operator()() override {
        for(const auto& pkg : m_package_list){
            create_symlink(pkg);
        }
        repo_add();
        m_callback(status::SUCCESS);
    }

private:
    bool repo_add();
    bool create_symlink(const package& pkg);
};

}
