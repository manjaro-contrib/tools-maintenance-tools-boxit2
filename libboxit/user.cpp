#include "user.h"
#include "utils.h"
#include "stdexcept"
#include <boost/log/trivial.hpp>
#include "fmt/format.h"

namespace boxit2 {

user::user(const std::string &name, const std::string &password)
    : m_name(name), m_password(utils::sha256(password))
{}

user::user(const std::string &name,
           const std::string &password,
           const std::initializer_list<user_permission_t> &permisions)
    : m_name(name), m_password(utils::sha256(password)), m_permissions(permisions)
{}

void user::emplace_permission(const user_permission_t &permission)
{
    if (permission.empty())
        throw std::invalid_argument("Permission name cannot be empty");

//    if (m_permissions.contains(permission))
//        BOOST_LOG_TRIVIAL(info) << fmt::format("The '{}' permission is already set.", permission);

    m_permissions.emplace(permission);
}

void user::emplace_permissions(const std::initializer_list<user_permission_t> &permissions)
{
    for (const auto &permission : permissions) {
        emplace_permission(permission);
    }
}

void user::remove_permission(const user_permission_t &permission)
{
    if (!check_permission(permission))
        throw std::invalid_argument(fmt::format("No such permission: '{}'", permission));

    m_permissions.erase(permission);
}

void user::remove_permissions(const std::initializer_list<user_permission_t> &permissions)
{
    for (const auto &permission : permissions) {
        remove_permission(permission);
    }
}

bool user::check_permission(const user_permission_t &permission)
{
    return m_permissions.contains(permission);
}

bool user::check_permissions(const std::initializer_list<user_permission_t> permissions)
{
    for (const auto &permission : permissions) {
        if (!check_permission(permission))
            return false;
    }

    return true;
}

const std::string &user::name() const
{
    return m_name;
}

const std::string &user::password_sha256() const
{
    return m_password;
}

}
