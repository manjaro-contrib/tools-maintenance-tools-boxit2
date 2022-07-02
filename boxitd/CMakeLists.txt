cmake_minimum_required(VERSION 3.5)
project(boxitd LANGUAGES CXX)


find_package(Boost 1.66.0 REQUIRED COMPONENTS fiber date_time filesystem system thread log log_setup)
find_package(OpenSSL REQUIRED)
find_package(fmt REQUIRED)
find_package(LibArchive REQUIRED)
find_package(PkgConfig REQUIRED)

find_package(CURL REQUIRED)
add_subdirectory(../thirdparty/plog plog)

pkg_check_modules(YAML_CPP REQUIRED yaml-cpp)
pkg_check_modules(SQLite3 REQUIRED sqlite3)

set(CMAKE_CXX_FLAGS "-Wall -Wextra -fPIC -fopenmp  -DBOOST_LOG_DYN_LINK")

find_package(OpenMP REQUIRED)
find_package(Protobuf REQUIRED)


add_executable(${PROJECT_NAME}
    ./global.h
    ./controllers/package_controller.h
    ./controllers/user_controller.h
    ./controllers/log_controller.h
    ./controllers/fs_controller.h
    ./services/auth_service.h
    ./services/package_service.h
    ./services/user_service.h
    ./services/permissions_service.h
    ./services/base_service.h
    ./services/fs_service.h
    ./utils/pacman_db_parser.h
    ./utils/grpc_streambuf.h
    ./models/packages/sources/ci_source.h
    ./models/packages/sources/package_source.h
    ./models/packages/sources/repo_source.h
    ./models/packages/package_repository.h
    ./models/permission.h
    ./utils/fs_watcher.h
    ./utils/repository_paths.h
    ./server.h
    ./ssl_server.h
    ./global.cpp
    ./main.cpp
    ./controllers/package_controller.cpp
    ./controllers/user_controller.cpp
    ./controllers/log_controller.cpp
    ./controllers/fs_controller.cpp
    ./services/auth_service.cpp
    ./services/package_service.cpp
    ./services/user_service.cpp
    ./services/permissions_service.cpp
    ./services/base_service.cpp
    ./services/fs_service.cpp
    ./utils/pacman_db_parser.cpp
    ./models/packages/sources/ci_source.cpp
    ./models/packages/sources/package_source.cpp
    ./models/packages/sources/repo_source.cpp
    ./models/packages/package_repository.cpp
    ./models/permission.cpp
    ./utils/fs_watcher.cpp
    ./utils/repository_paths.cpp
    ./server.cpp
    ./ssl_server.cpp
    ../thirdparty/url/src/Url.cc
    ./models/packages/db_access/commands/add.cpp
    ./models/packages/db_access/commands/add.h
    ./models/packages/db_access/commands/base.cpp
    ./models/packages/db_access/commands/base.h
    ./models/packages/db_access/commands/remove.cpp
    ./models/packages/db_access/commands/remove.h
    ./models/packages/db_access/commands/replace.cpp
    ./models/packages/db_access/commands/replace.h
    ./models/packages/db_access/commands/move.cpp
    ./models/packages/db_access/commands/move.h
    ./models/packages/db_access/access_queue.cpp
    ./models/packages/db_access/access_queue.h
    ./utils/boxit_auth_metadata_processor.h
    ./utils/boxit_auth_metadata_processor.cpp
    ./utils/archive_reader.h
    ./utils/archive_reader.cpp
    ./utils/https_downloader.h
    ./utils/https_downloader.cpp
    ./models/packages/ci_transaction.h

    ./utils/notification/boxit_message.h
    ./utils/notification/boxit_message.cpp
    ./utils/notification/boxit_message_builder.h
    ./utils/notification/boxit_message_builder.cpp
    ./utils/notification/base_boxit_message_provider.h
    ./utils/notification/base_boxit_message_provider.cpp
    ./utils/notification/mail/boxit_message_mail_provider.h
    ./utils/notification/mail/boxit_message_mail_provider.cpp

    ./commands/command.h
    ./commands/remove.h
    ./commands/synchronize.h
    ./commands/fetch_local.h

    ./models/repository.h
    ./models/rsection.h
    ./models/repository_manager.h

    ./utils/downloader.h


    ./commands/command.cpp
    ./commands/remove.cpp
    ./commands/synchronize.cpp
    ./commands/fetch_local.cpp

    ./models/rsection.cpp
    ./models/repository.cpp
    ./models/repository_manager.cpp

    ./utils/downloader.cpp
)
include_directories(
    ./
    ../thirdparty/thread_pool
    ${CURL_INCLUDE_DIR}
)


target_link_libraries(${PROJECT_NAME}
    libboxit
    OpenSSL::SSL
    OpenSSL::Crypto
    Boost::date_time 
    Boost::filesystem 
    Boost::system 
    Boost::thread 
    Boost::log 
    Boost::log_setup
    Boost::fiber
    Threads::Threads
    fmt::fmt
    OpenMP::OpenMP_CXX
    ${LibArchive_LIBRARIES}
    ${YAML_CPP_LIBRARIES}
    ${SQLite3_LIBRARIES}
    SQLiteCpp
    mailio
    plog
    ${CURL_LIBRARIES}
    )


if (NO_SSL)
    target_compile_definitions(${PROJECT_NAME} PUBLIC NO_SSL)
endif()

file(INSTALL ../thirdparty/repo-add DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/scripts/)
file(CREATE_LINK ${CMAKE_CURRENT_BINARY_DIR}/scripts/repo-add ${CMAKE_CURRENT_BINARY_DIR}/scripts/repo-remove SYMBOLIC)
