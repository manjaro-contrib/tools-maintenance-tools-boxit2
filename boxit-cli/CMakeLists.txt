cmake_minimum_required(VERSION 3.5)
 
project(boxit-cli)

find_package(Boost 1.72.0 COMPONENTS date_time filesystem system thread program_options)
find_package(PkgConfig REQUIRED)

pkg_check_modules(YAML_CPP REQUIRED yaml-cpp)
pkg_check_modules(OPENSSL REQUIRED openssl)


add_executable(${PROJECT_NAME}
    main.cpp
    authorizer.cpp
    authorizer.h
    user_management.cpp
    user_management.h
    package_management.cpp
    package_management.h
    service_base.cpp
    service_base.h
    client.cpp
    client.h
    global.cpp
    global.h
    )

include_directories(./)

target_link_libraries(${PROJECT_NAME}
    libboxit
    ${Boost_LIBRARIES}
    ${Threads_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    ${YAML_CPP_LIBRARIES}
    )

add_subdirectory(boxit-fuse)
