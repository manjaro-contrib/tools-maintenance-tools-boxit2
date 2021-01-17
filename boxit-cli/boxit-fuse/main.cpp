#include <fuse3/fuse.h>

#include <unistd.h>
#include <sys/types.h>
#include "boxitfs_fuse_operations.h"
#include "boxitfs.h"

static boxitfs_fuse_operations operations;

int main( int argc, char *argv[] )
{
    return fuse_main( argc, argv, &operations, new boxitfs() );
}
