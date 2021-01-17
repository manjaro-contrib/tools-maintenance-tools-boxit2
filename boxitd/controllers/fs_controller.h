#pragma once
#include <controllers/base_controller.h>
#include <protos/filesystem.pb.h>
class fs_controller : public base_controller
{
public:
    fs_controller();

    FsReply fs(const FsRequest&rq);
};
