cmake_minimum_required(VERSION 3.5)

project(protos)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")

find_package(Protobuf REQUIRED)
find_package(gRPC REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(PkgConfig REQUIRED)

pkg_check_modules(AbseilSyncrhonization REQUIRED absl_synchronization)

include_directories(${Protobuf_INCLUDE_DIRS})
include_directories(${GRPC_INCLUDE_DIRS})
include_directories(${CMAKE_CURRENT_BINARY_DIR})
set(PROTOS
    auth.proto
    user.proto
    package.proto
    filesystem.proto
    log.proto)

protobuf_generate_cpp(PROTO_HDRS PROTO_SRCS ${PROTOS})
grpc_generate_cpp(GRPC_HDRS GRPC_SRCS ${CMAKE_CURRENT_BINARY_DIR} ${PROTOS})

add_library(${PROJECT_NAME} ${PROTO_HDRS} ${PROTO_SRCS} ${GRPC_HDRS} ${GRPC_SRCS} )

add_definitions(-Dprotobuf_BUILD_SHARED_LIBS=ON)

target_link_libraries(${PROJECT_NAME} PUBLIC
    gRPC::grpc
    gRPC::grpc++
    protobuf::libprotobuf
    ${AbseilSyncrhonization_LIBRARIES}

    )
target_compile_options(${PROJECT_NAME} PUBLIC "-fPIC")
