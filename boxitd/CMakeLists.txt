cmake_minimum_required(VERSION 3.5)
project(boxitd)


find_package(Boost 1.72.0 REQUIRED COMPONENTS date_time filesystem system thread log log_setup)
find_package(OpenSSL REQUIRED)
find_package(SQLite3 REQUIRED)
find_package(LibArchive REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(YAML_CPP REQUIRED yaml-cpp)



add_executable(${PROJECT_NAME}
    main.cpp
    server.cpp
    server.h
    router.cpp
    router.h
    auth_controller.cpp
    auth_controller.h
    auth_service.cpp
    auth_service.h
    user_controller.cpp
    user_controller.h
    user_service.cpp
    user_service.h
    global.cpp
    global.h
    package_branch.cpp
    package_branch.h
    package.cpp
    package.h
    package_source.cpp
    package_source.h
    repo_source.cpp
    repo_source.h
    package_repository.cpp
    package_repository.h
    ci_source.cpp
    ci_source.h
    pacman_db_parser.cpp
    pacman_db_parser.h
    package_controller.cpp
    package_controller.h
    package_service.cpp
    package_service.h
    package_tree.cpp
    package_tree.h
    double_map.cpp
    double_map.h
    settings_manager.cpp
    settings_manager.h
)

target_link_libraries(${PROJECT_NAME}
    libboxit
    crypto
    ssl
    ${YAML_CPP_LIBRARIES}
    ${OpenSSL_LIBRARIES}
    ${Boost_LIBRARIES}
    ${Threads_LIBRARIES}
    ${SQLite3_LIBRARIES}
    ${LibArchive_LIBRARIES}

    SQLiteCpp
    moor
    )
