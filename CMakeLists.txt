cmake_minimum_required(VERSION 4.1)
project(HashCollision_Activity)

include(FetchContent)

set(CMAKE_CXX_STANDARD 23)

# libcrypto for hashing functions
find_package("OpenSSL" COMPONENTS "Crypto" REQUIRED)

# argparse for command line arguments
FetchContent_Declare(
        argparse
        URL "https://raw.githubusercontent.com/morrisfranken/argparse/refs/heads/master/include/argparse/argparse.hpp"
        DOWNLOAD_NO_EXTRACT TRUE
)
FetchContent_makeAvailable(argparse)

# Source files
add_executable(collision src/main.cpp)

# Includes and libraries
target_include_directories(collision PUBLIC ${OPENSSL_INCLUDE_DIR} ${argparse_SOURCE_DIR})
target_link_libraries(collision PUBLIC ${OPENSSL_LIBRARIES})
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")
