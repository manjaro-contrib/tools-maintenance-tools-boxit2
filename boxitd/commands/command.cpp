#include "command.h"

namespace bxt::commands {

command::command(options& parameters)
    : m_repository(parameters.repository)
    , m_pool_directory(parameters.pool_directory)
    , m_section_name(parameters.section_name)
    , m_branch_name(parameters.branch_name)
{
}

}
