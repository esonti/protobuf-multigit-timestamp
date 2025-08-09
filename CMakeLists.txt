cmake_minimum_required(VERSION 3.10)
project(TimestampServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(Protobuf REQUIRED)
find_package(gRPC REQUIRED)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src/generated)

# Generated protobuf sources
file(GLOB PROTO_SRCS "src/generated/*.cc")
file(GLOB PROTO_HDRS "src/generated/*.h")

# Source files
set(SOURCES
    src/main.cpp
    src/timestamp_service_impl.cpp
    ${PROTO_SRCS}
)

# Create executable
add_executable(timestamp_server ${SOURCES})

# Link libraries
target_link_libraries(timestamp_server 
    ${Protobuf_LIBRARIES}
    gRPC::grpc++
    gRPC::grpc++_reflection
)

# Compiler-specific options
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(timestamp_server PRIVATE -Wall -Wextra -pedantic)
endif()
