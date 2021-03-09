#!/bin/bash

git clone https://gitlab.com/LordTermor/BoxIt2.git boxit2
cmake -Bbuild ./boxit2 -DNO_SERVER=1 -DCMAKE_INSTALL_PREFIX=""
cmake --build build -- -j$(nproc)
DESTDIR="./boxit2-cli" cmake --install build
mv boxit2-cli/bin/boxit-fuse boxit2-cli/bin/boxit-fuse-app
