cmake_minimum_required(VERSION 3.20)
project(multicast_console LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(server Server.cpp)
add_executable(client Client.cpp)

target_link_libraries(server ws2_32)
target_link_libraries(client ws2_32)