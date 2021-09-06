cmake_minimum_required(VERSION 3.5)
project(BoxIt2)

if(NOT DEFINED VERSION)
    execute_process(COMMAND git --git-dir ./.git --work-tree ./ describe --always --tags
                    OUTPUT_VARIABLE RES
                    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
    string(STRIP ${RES} VERSION)
endif(NOT DEFINED VERSION)
add_definitions(-DBOXIT_VERSION=\"${VERSION}\")

set(CMAKE_CXX_STANDARD 20)

add_definitions(-DBOOST_ASIO_DISABLE_CONCEPTS -fopenmp)

add_subdirectory(libboxit)
if (NOT DEFINED NO_CLIENT)
    #add_subdirectory(${CMAKE_SOURCE_DIR}/thirdparty/simppl)
    #include_directories(${CMAKE_SOURCE_DIR}/thirdparty/simppl/include/)
    add_subdirectory(boxit-cli)

    if (NOT DEFINED NO_GUI)
        add_subdirectory(gui)
    endif(NOT DEFINED NO_GUI)

endif (NOT DEFINED NO_CLIENT)

if (NOT DEFINED NO_SERVER)

    set(MAILIO_BUILD_EXAMPLES OFF)
    set(MAILIO_BUILD_DOCUMENTATION OFF)
    set(SQLITECPP_INTERNAL_SQLITE OFF)
    set(SQLITECPP_RUN_CPPLINT OFF)
    set(SQLITECPP_RUN_CPPCHECK OFF)

    add_subdirectory(${CMAKE_SOURCE_DIR}/thirdparty/SQLiteCpp)
    add_subdirectory(${CMAKE_SOURCE_DIR}/thirdparty/moor/moor)
    add_subdirectory(${CMAKE_SOURCE_DIR}/thirdparty/url)
    add_subdirectory(${CMAKE_SOURCE_DIR}/thirdparty/mailio)

    include_directories(
      ${CMAKE_SOURCE_DIR}/thirdparty/SQLiteCpp/include
      ${CMAKE_SOURCE_DIR}/thirdparty/moor/moor
      ${CMAKE_SOURCE_DIR}/thirdparty/url/src
      ${CMAKE_SOURCE_DIR}/thirdparty/mailio/include
    )

    add_subdirectory(boxitd)
endif (NOT DEFINED NO_SERVER)

