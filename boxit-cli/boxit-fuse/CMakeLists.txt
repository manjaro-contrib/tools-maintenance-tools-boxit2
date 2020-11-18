cmake_minimum_required(VERSION 3.5)

project(boxit-fuse)

find_package(Boost 1.72.0 COMPONENTS date_time filesystem system thread program_options asio)
find_package(PkgConfig REQUIRED)

pkg_check_modules(YAML_CPP REQUIRED yaml-cpp)
pkg_check_modules(OPENSSL REQUIRED openssl)
pkg_check_modules(FUSE REQUIRED fuse3)
add_definitions(-D_FILE_OFFSET_BITS=64)

add_executable(${PROJECT_NAME}
    ../services/package_management.cpp
    ../services/package_management.h
    ../services/client.cpp
    ../services/client.h
    ../services/service_base.cpp
    ../services/service_base.h
    main.cpp
    )

target_link_libraries(${PROJECT_NAME}
    libboxit
    ${FUSE_LIBRARIES}
    ${Boost_LIBRARIES}
    ${Threads_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    ${YAML_CPP_LIBRARIES}
    )
