cmake_minimum_required(VERSION 3.5)

project(boxit-keyring)

add_library(${PROJECT_NAME} 
    ./dbusclient.cpp
    ./dbusserver.cpp
    ./dbusclient.h
    ./dbusserver.h
    ./keyring_service.h
)
include_directories(
    ./
)

target_link_libraries(${PROJECT_NAME} 
    libboxit
    simppl
)


add_executable(${PROJECT_NAME}-app
    ./main.cpp
)
target_link_libraries(${PROJECT_NAME}-app
    ${PROJECT_NAME}
)

install(TARGETS ${PROJECT_NAME})
