#pragma once

#define FUSE_USE_VERSION 30

#include <fuse3/fuse.h>

class boxitfs_fuse_operations : public fuse_operations
{
public:
    boxitfs_fuse_operations();


};
