#include "permission.h"
permission::permission(const std::string &permission_string)
{
    boost::split(m_parts, permission_string, boost::is_any_of("."));
}
