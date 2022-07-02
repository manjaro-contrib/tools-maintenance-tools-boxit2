#pragma once

#include "commands/command.h"
#include "models/rsection.h"

namespace bxt::commands {

class fetch_local : public command {
public:
    fetch_local(options& parameters);

    virtual ~fetch_local() = default;

    virtual void execute() override;

private:
    void fetch_available_packages(models::rsection* section);
};

}
