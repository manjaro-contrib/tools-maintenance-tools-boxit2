project(libboxit)
cmake_minimum_required(VERSION 3.5)


find_package(Protobuf REQUIRED)
find_package(fmt REQUIRED)

add_subdirectory(protos)

add_library(${PROJECT_NAME} SHARED
    settings_manager.h
    settings_manager.cpp
    user.h
    user.cpp
    routes.h
    package.cpp
    package.h
    double_map.cpp
    double_map.h
    utils.cpp
    utils.h
    types.h
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 17
    CXX_EXTENSIONS ON)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_BINARY_DIR} ./)
target_link_libraries(${PROJECT_NAME}
    PUBLIC
    "/usr/lib/libprotobuf.so"
    fmt::fmt
    protos
)

SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES PREFIX "")



get_target_property(OUT ${PROJECT_NAME} LINK_LIBRARIES)
message(STATUS ${OUT})
