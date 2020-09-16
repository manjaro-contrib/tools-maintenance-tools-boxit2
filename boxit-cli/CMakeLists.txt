cmake_minimum_required(VERSION 3.5)
 
project(boxit-cli)

find_package(Boost 1.72.0 COMPONENTS date_time filesystem system thread)
find_package(OpenSSL REQUIRED)

add_executable(${PROJECT_NAME}
    main.cpp
    authorizer.cpp
    authorizer.h
    user_management.cpp
    user_management.h)

target_link_libraries(${PROJECT_NAME}
    libboxit
    ${Boost_LIBRARIES}
    ${Threads_LIBRARIES}
    ${OpenSSL_LIBRARIES}
    )
