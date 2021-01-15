cmake_minimum_required(VERSION 3.5)

project(protos)

find_package(Protobuf REQUIRED)
include_directories(${Protobuf_INCLUDE_DIRS})
include_directories(${CMAKE_CURRENT_BINARY_DIR})
set(PROTOS
    auth.proto
    user.proto
    package.proto
    filesystem.proto)

protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS ${PROTOS})

add_definitions(-Dprotobuf_BUILD_SHARED_LIBS=ON)

add_library(${PROJECT_NAME} ${PROTO_SRCS} ${PROTO_HDRS})

target_link_libraries(${PROJECT_NAME} ${Protobuf_LIBRARIES})
target_compile_options(${PROJECT_NAME} PUBLIC "-fPIC")

