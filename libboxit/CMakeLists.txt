project(libboxit)
cmake_minimum_required(VERSION 3.5)


find_package(Protobuf REQUIRED)
find_package(fmt REQUIRED)
find_package(OpenSSL REQUIRED)

add_subdirectory(protos)

add_library(${PROJECT_NAME} STATIC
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

string(RANDOM LENGTH 32 CRYPTO_KEY)

target_compile_definitions(${PROJECT_NAME} PUBLIC CRYPTO_KEY=\"${CRYPTO_KEY}\")

set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 20
    CXX_EXTENSIONS ON)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_BINARY_DIR} ./)
target_link_libraries(${PROJECT_NAME}
    PUBLIC
    protos
    fmt::fmt
    OpenSSL::Crypto
    OpenSSL::SSL
)

SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES PREFIX "")

install(TARGETS ${PROJECT_NAME})
