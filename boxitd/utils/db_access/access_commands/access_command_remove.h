#pragma once
#include "access_command_base.h"
namespace db_access::commands {

class remove : public base {
public:
    template<typename TContainer>
    remove(const options<TContainer>&opts):base(opts){}

    void operator()() override {
        for(const auto& pkg : m_package_list){
            remove_symlink(pkg);
        }
        repo_remove();
        m_callback(status::SUCCESS);
    };
private:
    bool repo_remove();
    bool remove_symlink(const package& pkg);

};
}
