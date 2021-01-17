cmake_minimum_required(VERSION 3.5)

project(protos)

find_package(Protobuf REQUIRED)
find_package(gRPC REQUIRED)
find_package(OpenSSL REQUIRED)

include_directories(${Protobuf_INCLUDE_DIRS})
include_directories(${gRPC_INCLUDE_DIRS})
include_directories(${CMAKE_CURRENT_BINARY_DIR})
set(PROTOS
    auth.proto
    user.proto
    package.proto
    filesystem.proto)

get_target_property(grpc_cpp_plugin_location gRPC::grpc_cpp_plugin LOCATION)

PROTOBUF_GENERATE_CPP(PROTO_SRCS PROTO_HDRS ${PROTOS} PLUGIN protoc-gen-grpc=${GRPC_CPP_PLUGIN_PATH})

add_definitions(-Dprotobuf_BUILD_SHARED_LIBS=ON)

add_library(${PROJECT_NAME} ${PROTO_SRCS} ${PROTO_HDRS})

target_link_libraries(${PROJECT_NAME} PUBLIC
    protobuf::libprotobuf
            gRPC::grpc
            gRPC::grpc++)
target_compile_options(${PROJECT_NAME} PUBLIC "-fPIC")

