cmake_minimum_required(VERSION 3.14)
project(grpcImageContrast)

set(CMAKE_CXX_STANDARD 17)

find_package(gRPC REQUIRED)

add_subdirectory(proto)
add_subdirectory(server)
add_subdirectory(client)
