#pragma once

#include <string>
#include "types.h"
#include <set>
#include <initializer_list>
#include <yaml-cpp/yaml.h>

namespace boxit2 {

class user
{
public:
    user(const std::string &name, const std::string &password);
    user(const std::string &name,
         const std::string &password,
         const std::initializer_list<user_permission_t> &permisions);

    void emplace_permission(const user_permission_t &permission);
    void emplace_permissions(const std::initializer_list<user_permission_t> &permissions);

    void remove_permission(const user_permission_t &permission);
    void remove_permissions(const std::initializer_list<user_permission_t> &permissions);

    bool check_permission(const user_permission_t &permission);
    bool check_permissions(const std::initializer_list<user_permission_t> permissions);

    const std::string &name() const;
    const std::string &password_sha256() const;

    virtual ~user() = default;
private:
    std::string m_name;
    std::string m_password;

    std::set<user_permission_t> m_permissions;
};

}
