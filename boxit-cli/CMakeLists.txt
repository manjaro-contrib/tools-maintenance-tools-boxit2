cmake_minimum_required(VERSION 3.5)
 
project(boxit-cli)

find_package(Boost 1.66.0 COMPONENTS date_time filesystem system thread program_options)
find_package(PkgConfig REQUIRED)
find_package(Protobuf REQUIRED)
find_package(fmt REQUIRED)



pkg_check_modules(YAML_CPP REQUIRED yaml-cpp)
pkg_check_modules(OPENSSL REQUIRED openssl)
pkg_check_modules(SECRET REQUIRED libsecret-1 gio-2.0)


add_executable(${PROJECT_NAME}
    main.cpp
    ./global.cpp
    ./services/service_base.cpp
    ./services/user_management.cpp
    ./services/package_management.cpp
    ./services/client.cpp
    ./services/authorizer.cpp
    ./global.h
    ./services/service_base.h
    ./services/user_management.h
    ./services/package_management.h
    ./services/client.h
    ./services/authorizer.h
    ./utils/secret.cpp
    ./utils/secret.h
    )

include_directories(./)

target_include_directories(${PROJECT_NAME} PRIVATE ${SECRET_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME}
    libboxit
    fmt::fmt
    ${Boost_LIBRARIES}
    ${Threads_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    ${YAML_CPP_LIBRARIES}
    ${SECRET_LIBRARIES}
    )

add_subdirectory(boxit-fuse)
install(TARGETS ${PROJECT_NAME})
