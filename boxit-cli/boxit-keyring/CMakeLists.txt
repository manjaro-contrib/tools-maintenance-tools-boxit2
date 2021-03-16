cmake_minimum_required(VERSION 3.5)

project(boxit-keyring)

add_library(${PROJECT_NAME} 
    ./dbusclient.cpp
    ./dbusserver.cpp
    ./main.cpp
    ./dbusclient.h
    ./dbusserver.h
)
include_directories(
    ./
)

target_link_libraries(${PROJECT_NAME} 
    simppl
)
