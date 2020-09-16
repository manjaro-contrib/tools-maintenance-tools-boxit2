#pragma once
#include <protos/package.pb.h>
class package_controller
{
public:
    static PullReply pull(const PullRequest&);
};
