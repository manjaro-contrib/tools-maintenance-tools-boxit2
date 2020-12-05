cmake_minimum_required(VERSION 3.5)
project(BoxIt2)

set(SQLITECPP_INTERNAL_SQLITE OFF)
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/thirdparty/SQLiteCpp)
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/thirdparty/moor/moor)
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/thirdparty/url)

if(NOT DEFINED VERSION)
    execute_process(COMMAND git --git-dir ./.git --work-tree ./ describe --always --tags
                    OUTPUT_VARIABLE RES
                    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
    string(STRIP ${RES} VERSION)
endif(NOT DEFINED VERSION)
add_definitions(-DBOXIT_VERSION=\"${VERSION}\")

set(CMAKE_CXX_STANDARD 20)


include_directories(
  ${CMAKE_CURRENT_LIST_DIR}/thirdparty/SQLiteCpp/include
  ${CMAKE_CURRENT_LIST_DIR}/thirdparty/moor/moor
  ${CMAKE_CURRENT_LIST_DIR}/thirdparty/url/src
)
add_definitions(-DBOOST_ASIO_DISABLE_CONCEPTS -fopenmp)

add_subdirectory(libboxit)
add_subdirectory(boxit-cli)
add_subdirectory(boxitd)

