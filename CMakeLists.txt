cmake_minimum_required(VERSION 3.5)
project(BoxIt2)

add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/thirdparty/SQLiteCpp)
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/thirdparty/moor/moor)

set(CMAKE_CXX_STANDARD 17)


include_directories(
  ${CMAKE_CURRENT_LIST_DIR}/thirdparty/SQLiteCpp/include
  ${CMAKE_CURRENT_LIST_DIR}/thirdparty/moor/moor


)

add_subdirectory(libboxit)
add_subdirectory(boxit-cli)
add_subdirectory(boxitd)

